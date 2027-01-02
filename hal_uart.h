#ifndef HAL_UART_H
#define HAL_UART_H

#include <stdint.h>

/* Initializes  the UART peripheral at the requested baud rate */
void hal_uart_init(uint32_t baud);

/* Transmits a null-terminated  C-string over UART */
void uart_write_str(const char *s);

#endif
