#include "uart_poll_init.h"
#include "field_manipulate.h"
#include "reg_sysc_sec_per.h"
#include <stddef.h>

/**
 * @brief 复位 UART1，配置波特率、帧格式和 FIFO，供轮询收发使用。
 * @param huart UART1 句柄，包含串口格式及接收超时设置。
 * @retval HAL_OK UART1 已配置。
 * @retval HAL_INVALIAD_PARAM 句柄为空或所选外设不是 UART1。
 */
HAL_StatusTypeDef no3_uart_poll_init(UART_HandleTypeDef *huart)
{
    if (huart == NULL || huart->UARTX != UART1)
        return HAL_INVALIAD_PARAM;

    /* Match the pinned SDK's UART1 clock/reset and format sequence without
     * HAL_UART_MSP_Init's interrupt-table and CLIC operations. */
    SYSC_SEC_PER->PD_PER_CLKG0 = SYSC_SEC_PER_CLKG_CLR_UART1_MASK;
    SYSC_SEC_PER->PD_PER_SRST0 = SYSC_SEC_PER_SRST_CLR_UART1_N_MASK;
    SYSC_SEC_PER->PD_PER_SRST0 = SYSC_SEC_PER_SRST_SET_UART1_N_MASK;
    SYSC_SEC_PER->PD_PER_CLKG0 = SYSC_SEC_PER_CLKG_SET_UART1_MASK;
    huart->UARTX->IDR = 0xffffffffu;
    REG_FIELD_WR(huart->UARTX->LCR, UART_LCR_BRWEN, 1);
    huart->UARTX->BRR = huart->Init.BaudRate;
    REG_FIELD_WR(huart->UARTX->LCR, UART_LCR_BRWEN, 0);
    huart->UARTX->FCR = UART_FCR_TFRST_MASK | UART_FCR_RFRST_MASK |
                        UART_FCR_FIFOEN_MASK;
    huart->UARTX->LCR = FIELD_BUILD(UART_LCR_DLS, huart->Init.WordLength) |
                        FIELD_BUILD(UART_LCR_STOP, huart->Init.StopBits) |
                        FIELD_BUILD(UART_LCR_PARITY, huart->Init.Parity) |
                        FIELD_BUILD(UART_LCR_MSB, huart->Init.MSBEN) |
                        FIELD_BUILD(UART_LCR_RXEN, 1);
    huart->UARTX->RTOR = huart->RTOValue;
    huart->gState = HAL_UART_STATE_READY;
    huart->RxState = HAL_UART_STATE_READY;
    return HAL_OK;
}
