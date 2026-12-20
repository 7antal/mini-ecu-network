/* ECU A - sensor ECU.
 * Uses register-level drivers: gpio, uart.*/
#include <stdint.h>
#include "gpio.h"
#include "uart.h"
#include "systick.h"

/* USART3 (RM0433 sec. 48) */
#define USART_CR1_UE    (1u << 0)
#define USART_CR1_TE    (1u << 3)
#define USART_ISR_TXE   (1u << 7)


int main(void)
{
    systick_init();
    uart_init(115200);
    uart_write("ECU A: smoke test OK\r\n"); 
    for (;;) { uart_write("tick\r\n"); delay_ms(1000); }
}
