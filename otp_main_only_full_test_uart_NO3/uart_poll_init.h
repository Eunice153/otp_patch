#ifndef UART_POLL_INIT_H
#define UART_POLL_INIT_H

#include "ls_hal_uart.h"

/* UART1 only; no IRQ registration or privileged CSR/CLIC accesses. */
HAL_StatusTypeDef no3_uart_poll_init(UART_HandleTypeDef *huart);

#endif
