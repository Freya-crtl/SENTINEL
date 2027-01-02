#ifndef HAL_UART_H
#define HAL_UART_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void hal_uart_init(uint32_t baud);
void uart_write_str(const char *s);
int  hal_uart_read_byte(void);  /* Returns 0..255 if byte ready, -1 if empty */

#ifdef __cplusplus
}
#endif

/* Initializes  the UART peripheral at the requested baud rate */
void hal_uart_init(uint32_t baud);

/* Transmits a null-terminated  C-string over UART */
void uart_write_str(const char *s);

#endif
