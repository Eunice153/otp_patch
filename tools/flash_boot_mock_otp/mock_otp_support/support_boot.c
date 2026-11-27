#include <stddef.h>
#include <stdint.h>
#include "proof_values.h"
extern uint32_t rom_crc32(const void *, uint32_t);
extern void rom_boot_flash_read(uint32_t offset, void *buffer, uint32_t length);
extern void *mock_rom_memset(void *, int, size_t);
/* 在串口可发送时输出启动证明，等待超时就退出打印。 */
static void message(const char *s)
{
    volatile uint32_t *tx = (volatile uint32_t *)0x400A1004;
    volatile uint32_t *status = (volatile uint32_t *)0x400A1020;
    for (; *s; ++s) {
        unsigned limit = 0xF4240;
        while (!(*status & (1u << 9)))
            if (--limit == 0)
                return;
        *tx = (uint8_t)*s;
    }
}
/* 用固定字节覆盖整块目标区，验证下一步实际解压了 V2。 */
void erase_expand_area(void)
{
    mock_rom_memset((void *)0x1011C000, 0xA5, 0x4000);
    message("V2 SRAM DESTINATION CLEARED\r\n");
}
/* 对展开后的 SRAM 代码校验 CRC，失败时停止后续启动。 */
void check_expand_area(void)
{
    if (rom_crc32((const void *)0x1011C000, V2_EXPANDED_LENGTH) != V2_EXPANDED_CRC) {
        message("V2 EXPANDED CRC ERROR\r\n");
        for (;;) {}
    }
    message("V2 SELF DECOMPRESS OK\r\n");
}

#define FLASH_TEST_BYTES 0x4000u
#define NO3_ENTRY 0x10000000u

/**
 * @brief V2 接管中断后，通过 ROM 读取 NO3 的启动头和完整程序。
 * @param offset NO3 启动头在测试 Flash 中的偏移。
 * @param image_size 启动头加 NO3 程序的总字节数。
 * @param body_crc 构建时计算的 NO3 程序 CRC。
 */
void load_no3_after_v2(uint32_t offset, uint32_t image_size, uint32_t body_crc)
{
    uint32_t header[64];
    uint32_t status;
    void *const destination = (void *)NO3_ENTRY;

    /* 确认 ROM 会选 IRQ30 读取路径，避免轮询路径掩盖中断问题。 */
    __asm__ volatile ("csrr %0, mstatus" : "=r"(status) :: "memory");
    if (!(status & (1u << 3))) {
        message("ROM FLASH IRQ30 NOT ENABLED\r\n");
        for (;;) {}
    }
    /* 先限制 Flash 范围，再校验启动头中的长度、执行地址和 CRC。 */
    if (offset >= FLASH_TEST_BYTES || image_size <= sizeof(header) ||
        image_size > FLASH_TEST_BYTES - offset)
        goto failed;
    rom_boot_flash_read(offset, header, sizeof(header));
    if (header[0] != 0xa5a53c3c || header[1] != 0x5a5ac3c3 ||
        header[2] != sizeof(header) || header[3] != image_size - sizeof(header) ||
        header[62] != NO3_ENTRY || header[63] != rom_crc32(header, sizeof(header) - 4u))
        goto failed;

    /* 清掉复位前的 SRAM 内容，确保 CRC 通过确实来自本次 Flash 加载。 */
    mock_rom_memset(destination, 0xa5, header[3]);
    rom_boot_flash_read(offset + sizeof(header), destination, header[3]);
    if (rom_crc32(destination, header[3]) != body_crc)
        goto failed;
    __asm__ volatile ("fence.i" ::: "memory");
    message("ROM FLASH READ AFTER V2 OK\r\n");
    message("ROM NO3 HEADER AND BODY VERIFIED\r\n");
    return;

failed:
    message("ROM FLASH READ AFTER V2 ERROR\r\n");
    for (;;) {}
}

/* 交给 NO3 前只读取 ROM 看门狗，确认控制位有效且计数器仍在运行。 */
void test_observe_boot_watchdog(void)
{
    volatile uint32_t * const control = (volatile uint32_t *)0x400a1804;
    volatile uint32_t * const counter = (volatile uint32_t *)0x400a1808;
    uint32_t initial = *counter;

    if ((*control & 3u) != 3u) {
        message("ROM IWDT1 NOT ACTIVE BEFORE NO3\r\n");
        return;
    }
    for (unsigned polls = 100000; polls; --polls) {
        if (*counter != initial) {
            message("ROM IWDT1 ACTIVE AND COUNTING BEFORE NO3\r\n");
            return;
        }
    }
    message("ROM IWDT1 COUNTER NOT MOVING BEFORE NO3\r\n");
}

/* 读取 ROM 设置的计数器访问位，并记录 U 模式能否读 cycle。 */
void test_report_cycle_access(void)
{
    uint32_t counter_enable;

    __asm__ volatile ("csrr %0, mcounteren" : "=r"(counter_enable));
    message((counter_enable & 1) ? "NO3 CYCLE READ ENABLED\r\n"
                                : "NO3 CYCLE READ DISABLED\r\n");
}
