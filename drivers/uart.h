/* UART driver API - Week 1. YOU implement drivers/uart.c (register level, no HAL).
 * Reference: RM0433, USART chapter. */
#ifndef UART_H
#define UART_H
#include <stdint.h>
#include <stddef.h>
#define UART_BASE_ADDRESS ((volatile uint32_t *) 0x40004800u)
#define USART_BRR_ofs (0x0C / 4)
#define USART3_CLK_HZ  125000000u   /* Renode: frequency of usart3 */
#define USART_TDR_ofs  (0x28u / 4)
#define USART3_ISR_ofs (0x1Cu / 4)
#define RXFNEIE (1u << 5)
#define USART_RDR_ofs (0x24 / 4)
#define NVIC_ISER1 ((volatile uint32_t *)0xE000E104)
#define IRQ39 (1u << 7)


typedef enum { UART_OK = 0, UART_ERR_PARAM, UART_ERR_TIMEOUT } uart_status_t;
uart_status_t uart_init(uint32_t baud);                 /* USART3, 8N1, TX + RX     */
void          uart_putc(char c);                        /* blocking                 */
void          uart_write(const char *s);                /* blocking, null-terminated */
/* Step 2 of Week 1 (interrupt-driven RX with a ring buffer): */
size_t        uart_read(uint8_t *buf, size_t max_len);  /* non-blocking, from RX ring buffer */

#endif
