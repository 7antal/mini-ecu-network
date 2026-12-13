/* UART driver API - Week 1. YOU implement drivers/uart.c (register level, no HAL).
 * Reference: RM0433, USART chapter. */
#ifndef UART_H
#define UART_H
#include <stdint.h>
#include <stddef.h>

typedef enum { UART_OK = 0, UART_ERR_PARAM, UART_ERR_TIMEOUT } uart_status_t;

uart_status_t uart_init(uint32_t baud);                 /* USART3, 8N1, TX + RX     */
void          uart_putc(char c);                        /* blocking                 */
void          uart_write(const char *s);                /* blocking, null-terminated */
/* Step 2 of Week 1 (interrupt-driven RX with a ring buffer): */
size_t        uart_read(uint8_t *buf, size_t max_len);  /* non-blocking, from RX ring buffer */

#endif
