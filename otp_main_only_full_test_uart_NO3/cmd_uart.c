#include "cmd_uart.h"
#include "cmd_dispatch.h"
#include "ls_hal_uart.h"
#include "ls_msp_uart.h"
#include "ls_msp_timer.h"
#include "reg_sysc_app_per.h"
#include "ls_soc_gpio.h"
#include "ls_soc_pinmux.h"
#include "field_manipulate.h"
#include <stdbool.h>
#include <stddef.h>

#define CMD_UART_PORT       UART1
#define CMD_UART_TX_PIN     PN04
#define CMD_UART_RX_PIN     PN03
#define CMD_UART_BAUD       115200u

static UART_HandleTypeDef s_huart;

enum {
    ST_SOF = 0, ST_CMD, ST_LEN_H, ST_LEN_L, ST_DATA,
    /* 0x40/0x41 大数据：4B 长度 + 大缓冲 */
    ST_BULK_LEN0, ST_BULK_LEN1, ST_BULK_LEN2, ST_BULK_LEN3, ST_BULK_DATA
};

/* 普通半帧无后续字节时，限制 UART 状态寄存器的空轮询次数。
 * UART 寄存器访问耗时随板上时钟变化，实际恢复时间以板测为准。 */
#define CMD_FRAME_GAP_CNT   0x4E20
/* 大帧允许 USB 串口分段。用 tick 计时，接收新字节只延长空闲期限。
 * LSBSTIM 的 PSC 字段只有 16 位，75 MHz 无法直接分频到 1 kHz；
 * 取最大分频 65536，tick 频率约 1144 Hz，所有超时按实际频率换算。 */
#define BULK_TIMER_PSC      0xFFFFu
#define BULK_TICK_HZ        ((SDK_PCLK_MHZ * 1000000u) / (BULK_TIMER_PSC + 1u))
#define BULK_MS_TO_TICKS(ms) (((ms) * BULK_TICK_HZ + 999u) / 1000u)
#define CMD_BULK_IDLE_TICKS BULK_MS_TO_TICKS(1000u)
#define CMD_BULK_SLACK_TICKS BULK_MS_TO_TICKS(2000u)
/* 8N1 每字节占 10 位。预算含 6 字节帧头、两倍线速传输时间和额外余量。 */
#define CMD_BULK_TOTAL_TICKS(size) (CMD_BULK_SLACK_TICKS + \
    BULK_MS_TO_TICKS((((size) + 6u) * 20000u + CMD_UART_BAUD - 1u) / CMD_UART_BAUD))
_Static_assert(CMD_BULK_TOTAL_TICKS(CMD_BULK_MAX_DATA + CMD_BULK_MAX_EXTRA) < UINT16_MAX,
               "Bulk receive budget must fit the 16-bit tick counter");

static uint8_t  s_state;
static uint8_t  s_cmd;
static uint16_t s_need;
static uint16_t s_len;
static uint32_t s_idle_cnt;
static uint8_t  s_buf[CMD_MAX_DATA];
static uint8_t  s_out[CMD_MAX_DATA];

/* 0x40/0x41 大数据缓冲：128KB 输入 + 128KB 输出。
 * 0x40 头部最多 3+1+32+16B，0x41 无头。 */
static uint8_t  s_bulk_in[CMD_BULK_MAX_EXTRA + CMD_BULK_MAX_DATA];
static uint8_t  s_bulk_out[CMD_BULK_MAX_DATA];
static uint32_t s_bulk_need;
static uint32_t s_bulk_len;
static uint16_t s_bulk_start_tick;
static uint16_t s_bulk_last_tick;
static uint16_t s_bulk_timeout_tick;

/**
 * @brief 判断接收状态机正在解析大帧长度还是正在接收大帧数据。
 * @return 处于任一大帧状态时返回非零，否则返回 0。
 */
static inline int bulk_state(void)
{
    return s_state >= ST_BULK_LEN0;
}

/**
 * @brief 读取 UART1 接收 FIFO 的状态。
 * @return FIFO 中有数据时返回非零，否则返回 0。
 */
static inline int uart_rx_ready(void)
{
    return REG_FIELD_RD(CMD_UART_PORT->SR, UART_SR_RFNE) != 0;
}

/**
 * @brief 从 UART1 接收 FIFO 取一个字节。
 * @return 接收寄存器低 8 位。调用前应确认 FIFO 有数据。
 */
static inline uint8_t uart_rx_byte(void)
{
    return (uint8_t)(CMD_UART_PORT->RBR & 0xFF);
}

/**
 * @brief 等待 UART1 发送 FIFO 有空间，再写入一个字节。
 * @param b 待发送字节。
 */
static inline void uart_tx_byte(uint8_t b)
{
    while (!REG_FIELD_RD(CMD_UART_PORT->SR, UART_SR_TFNF)) { }
    CMD_UART_PORT->TBR = b;
}

/**
 * @brief 按顺序逐字节发送一段缓冲区。
 * @param p 待发送数据。
 * @param n 要发送的字节数。
 */
static void uart_tx_buf(const uint8_t *p, uint32_t n)
{
    while (n--) {
        uart_tx_byte(*p++);
    }
}

/**
 * @brief 初始化 NO3 的 1 kHz 大帧计时器，不注册或启用中断。
 */
static void bulk_timer_init(void)
{
    SYSC_APP_PER->PD_PER_CLKG0 = SYSC_APP_PER_CLKG_CLR_BSTIM1_MASK;
    SYSC_APP_PER->PD_PER_SRST0 = SYSC_APP_PER_SRST_CLR_BSTIM1_N_MASK;
    SYSC_APP_PER->PD_PER_SRST0 = SYSC_APP_PER_SRST_SET_BSTIM1_N_MASK;
    SYSC_APP_PER->PD_PER_CLKG0 = SYSC_APP_PER_CLKG_SET_BSTIM1_MASK;
    LSBSTIM->IDR = UINT32_MAX;
    LSBSTIM->PSC = BULK_TIMER_PSC;
    LSBSTIM->ARR = UINT16_MAX;
    LSBSTIM->EGR = TIMER_EGR_UG;
    LSBSTIM->CR1 = TIMER_CR1_CEN;
}

/**
 * @brief 等待启动日志发完，将 UART1 配成 115200 8N1 轮询模式，并初始化帧状态。
 */
void cmd_uart_init(void)
{
    /* 日志和命令共用 UART1：等日志发送完再重新配置，
     * 否则 HAL_UART_Init 复位 FIFO 会把最后一行日志截断。
     * 加超时上限，避免 BUSY 异常时死等。 */
    for (volatile uint32_t i = 0;
         i < 1000000 && REG_FIELD_RD(CMD_UART_PORT->SR, UART_SR_BUSY);
         i++) { }

    pinmux_uart1_init(CMD_UART_TX_PIN, CMD_UART_RX_PIN);
    io_pull_write(CMD_UART_RX_PIN, IO_PULL_UP);

    s_huart.UARTX           = CMD_UART_PORT;
    s_huart.RTOValue        = 0x05;
    s_huart.Init.BaudRate   = UART_BAUDRATE_115200;
    s_huart.Init.MSBEN      = 0;
    s_huart.Init.Parity     = UART_NOPARITY;
    s_huart.Init.StopBits   = UART_STOPBITS1;
    s_huart.Init.WordLength = UART_BYTESIZE8;
    /* 用户模式不能访问 CLIC，用不带中断的初始化 */
    no3_uart_poll_init(&s_huart);
        // LOG_I("UART1 BRR=0x%08X", UART1->BRR);
    /* 硬件接收超时，用于半帧复位 */
    CMD_UART_PORT->RTOR = 0x05;
    REG_FIELD_WR(CMD_UART_PORT->LCR, UART_LCR_RTOEN, 1);
    bulk_timer_init();

    s_state = ST_SOF;
    s_len   = 0;
    s_bulk_need = 0;
    s_bulk_len  = 0;
}

/**
 * @brief 发送短帧应答，长度以两个大端字节编码。
 * @param cmd 原请求的命令号。
 * @param status 单字节应答状态。
 * @param data 应答数据，len 为零时可传 NULL。
 * @param len 应答数据的字节数。
 */
static void send_frame(uint8_t cmd, int8_t status,
                       const uint8_t *data, uint16_t len)
{
    uart_tx_byte(CMD_SOF);
    uart_tx_byte(cmd);
    uart_tx_byte((uint8_t)status);      /* 负数按补码发送：-3 -> 0xFD */
    uart_tx_byte((uint8_t)(len >> 8));
    uart_tx_byte((uint8_t)(len & 0xFF));
    if (len != 0 && data != NULL) {
        uart_tx_buf(data, len);
    }
}

/**
 * @brief 发送大帧应答，长度以四个大端字节编码。
 * @param cmd 原请求的命令号。
 * @param status 单字节应答状态。
 * @param data 应答数据，len 为零时可传 NULL。
 * @param len 应答数据的字节数。
 */
static void send_bulk_frame(uint8_t cmd, int8_t status,
                            const uint8_t *data, uint32_t len)
{
    uart_tx_byte(CMD_SOF);
    uart_tx_byte(cmd);
    uart_tx_byte((uint8_t)status);
    uart_tx_byte((uint8_t)(len >> 24));
    uart_tx_byte((uint8_t)(len >> 16));
    uart_tx_byte((uint8_t)(len >> 8));
    uart_tx_byte((uint8_t)len);
    if (len != 0 && data != NULL) {
        uart_tx_buf(data, len);
    }
}

/**
 * @brief 通过 volatile 逐字节清零缓冲区。
 * @param data 待擦除的数据起始地址。
 * @param length 清零的字节数。
 */
static void clear_frame_bytes(volatile uint8_t *data, uint32_t length)
{
    for (uint32_t i = 0; i < length; i++)
        data[i] = 0;
}

/**
 * @brief 清除已接收的 SM4 大帧口令，半帧最多清除实际收到的口令字节。
 */
static void clear_bulk_password(void)
{
    uint32_t password_len;

    if (s_cmd != CMD_SM4_BULK || s_bulk_len <= 4 || !(s_bulk_in[1] & 0x80))
        return;
    password_len = s_bulk_in[3];
    if (password_len > s_bulk_len - 4)
        password_len = s_bulk_len - 4;
    clear_frame_bytes(s_bulk_in + 4, password_len);
}

/**
 * @brief 到达空闲或整帧期限时丢弃大帧，并擦除已接收的口令。
 */
static void check_bulk_timeout(uint16_t now)
{
    /* 用无符号差值处理 16 位硬件计数器回绕。 */
    if ((uint16_t)(now - s_bulk_last_tick) < CMD_BULK_IDLE_TICKS &&
        (uint16_t)(now - s_bulk_start_tick) < s_bulk_timeout_tick)
        return;

    if (s_state == ST_BULK_DATA)
        clear_bulk_password();
    s_bulk_need = 0;
    s_bulk_len = 0;
    s_state = ST_SOF;
}

/**
 * @brief 分发完整短帧，擦除请求数据后发出应答。
 */
static void handle_frame(void)
{
    uint16_t out_len = 0;
    int8_t status = cmd_dispatch(s_cmd, s_buf, s_len, s_out, &out_len);
    clear_frame_bytes(s_buf, s_len);
    send_frame(s_cmd, status, s_out, out_len);
}

/**
 * @brief 分发完整 SM4 或 SM3 大帧，清除暂存口令并发送大帧应答。
 */
static void handle_bulk_frame(void)
{
    uint32_t out_len = 0;
    int8_t status;

    if (s_cmd == CMD_SM4_BULK) {
        status = cmd_bulk_dispatch(s_bulk_in, s_bulk_need,
                                   s_bulk_out, &out_len);
    } else {
        status = cmd_sm3_bulk_dispatch(s_bulk_in, s_bulk_need,
                                       s_bulk_out, &out_len);
    }
    clear_bulk_password();
    send_bulk_frame(s_cmd, status, s_bulk_out, out_len);
}

/**
 * @brief 轮询 UART 接收数据并推进短帧、大帧状态机。
 * @note 完整帧才分发。超时的半帧被丢弃，并按已接收长度清理缓冲区或口令。
 */
void cmd_uart_poll(void)
{
    /* UART 硬件的短超时只用于普通帧。大帧按独立的毫秒计时处理。 */
    if (REG_FIELD_RD(CMD_UART_PORT->RIF, UART_RTO)) {
        CMD_UART_PORT->ICR = UART_IT_RTO;
        if (s_state != ST_SOF && !bulk_state()) {
            clear_frame_bytes(s_buf, s_len);
            s_state = ST_SOF;
            s_len   = 0;
        }
    }

    if (!uart_rx_ready()) {
        if (bulk_state()) {
            check_bulk_timeout((uint16_t)LSBSTIM->CNT);
        } else if (s_state != ST_SOF) {
            /* 短帧保留 FIFO 读空后硬件 RTO 不再置位时的兜底。 */
            if (++s_idle_cnt > CMD_FRAME_GAP_CNT) {
                clear_frame_bytes(s_buf, s_len);
                s_state = ST_SOF;
                s_len = 0;
                s_idle_cnt = 0;
            }
        } else {
            s_idle_cnt = 0;
        }
        return;
    }

    s_idle_cnt = 0;

    while (uart_rx_ready()) {
        if (bulk_state()) {
            uint16_t now = (uint16_t)LSBSTIM->CNT;

            /* 先处理到期的旧帧，再解释 FIFO 中的新字节。 */
            check_bulk_timeout(now);
            s_bulk_last_tick = now;
        }
        uint8_t b = uart_rx_byte();

        switch (s_state) {
        case ST_SOF:
            if (b == CMD_SOF) {
                s_bulk_start_tick = (uint16_t)LSBSTIM->CNT;
                s_state = ST_CMD;
            }
            break;

        case ST_CMD:
            s_cmd = b;
            if (b == CMD_SM4_BULK || b == CMD_SM3_BULK) {
                s_bulk_need = 0;
                s_bulk_last_tick = (uint16_t)LSBSTIM->CNT;
                s_bulk_timeout_tick = CMD_BULK_SLACK_TICKS;
                s_state = ST_BULK_LEN0;
            } else {
                s_state = ST_LEN_H;
            }
            break;

        case ST_LEN_H:
            s_need = (uint16_t)b << 8;
            s_state = ST_LEN_L;
            break;

        /* 拼好短帧长度后，按缓冲区容量决定接收还是重新找帧头。 */
        case ST_LEN_L:
            s_need |= b;
            s_len = 0;
            if (s_need > CMD_MAX_DATA) {
                s_state = ST_SOF;
            } else if (s_need == 0) {
                handle_frame();
                s_state = ST_SOF;
            } else {
                s_state = ST_DATA;
            }
            break;

        case ST_DATA:
            s_buf[s_len++] = b;
            if (s_len >= s_need) {
                handle_frame();
                s_state = ST_SOF;
            }
            break;

        case ST_BULK_LEN0:
            s_bulk_need = (uint32_t)b << 24;
            s_state = ST_BULK_LEN1;
            break;

        case ST_BULK_LEN1:
            s_bulk_need |= (uint32_t)b << 16;
            s_state = ST_BULK_LEN2;
            break;

        case ST_BULK_LEN2:
            s_bulk_need |= (uint32_t)b << 8;
            s_state = ST_BULK_LEN3;
            break;

        /* 拼好大帧长度后检查输入缓冲区容量。 */
        case ST_BULK_LEN3:
            s_bulk_need |= (uint32_t)b;
            s_bulk_len = 0;
            if (s_bulk_need > sizeof(s_bulk_in)) {
                s_state = ST_SOF;
            } else if (s_bulk_need == 0) {
                handle_bulk_frame();
                s_state = ST_SOF;
            } else {
                /* 长度合法后扩大整帧预算，起点仍为原始帧头。 */
                s_bulk_timeout_tick = CMD_BULK_TOTAL_TICKS(s_bulk_need);
                s_state = ST_BULK_DATA;
            }
            break;

        case ST_BULK_DATA:
            s_bulk_in[s_bulk_len++] = b;
            if (s_bulk_len >= s_bulk_need) {
                handle_bulk_frame();
                s_state = ST_SOF;
            }
            break;

        default:
            s_state = ST_SOF;
            break;
        }
    }
}
