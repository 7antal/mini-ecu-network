/* ECU A - SMOKE TEST ONLY.
 * Proves the toolchain + Renode setup works by printing to USART3 with raw addresses.
 * Week 1 task: replace these magic numbers with YOUR drivers (rcc / gpio / uart). */
#include <stdint.h>
#include "gpio.h"

#define REG32(addr) (*(volatile uint32_t *)(addr))

/* RCC (RM0433 sec. 8) */
#define RCC_BASE        0x58024400u
#define RCC_APB1LENR    REG32(RCC_BASE + 0xE8u)
#define RCC_USART3EN    (1u << 18)

/* USART3 (RM0433 sec. 48) */
#define USART3_BASE     0x40004800u
#define USART3_CR1      REG32(USART3_BASE + 0x00u)
#define USART3_ISR      REG32(USART3_BASE + 0x1Cu)
#define USART3_TDR      REG32(USART3_BASE + 0x28u)
#define USART_CR1_UE    (1u << 0)
#define USART_CR1_TE    (1u << 3)
#define USART_ISR_TXE   (1u << 7)

static void putc_raw(char c)
{
    while ((USART3_ISR & USART_ISR_TXE) == 0u) { }   /* wait until TX register is empty */
    USART3_TDR = (uint32_t)c;
}

static void puts_raw(const char *s)
{
    while (*s != '\0') { putc_raw(*s++); }
}

int main(void)
{
    RCC_APB1LENR |= RCC_USART3EN;            /* 1. turn on the peripheral clock */
    USART3_CR1 = USART_CR1_UE | USART_CR1_TE; /* 2. enable USART + transmitter */
    puts_raw("ECU A: smoke test OK\r\n"); 
    gpio_init(GPIO_PORT_A, 5, GPIO_MODE_OUTPUT);
    gpio_write(GPIO_PORT_A, 5, true);
    for (;;) { }
}
