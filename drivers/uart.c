#include "uart.h"
#include "gpio.h"
#define GPIOx_AFRH_offset  (0x24 / 4)
#define USART3_ISR_TXE (1u<<7)
#define AF7 7

uart_status_t uart_init(uint32_t baud){
    uint8_t  pinTx = 8;
    uint8_t  pinRx = 9;
    volatile uint32_t *afrh;
    volatile uint32_t *gpio = get_gpio(GPIO_PORT_D);
    volatile uint32_t *brr;
    volatile uint32_t *CR1;
    if (baud == 0u) { return UART_ERR_PARAM; }
    if(gpio == NULL) { return UART_ERR_PARAM; }

    // 1. AF mode:
    gpio_init(GPIO_PORT_D, pinTx, GPIO_MODE_AF);
    gpio_init(GPIO_PORT_D, pinRx, GPIO_MODE_AF);

    // 2. AF7
    // Set AFRH register to AF7 for uart3 for PD8 (pin 8) and PD9 (pin9)
    // Page 546/3329
    afrh = (gpio + GPIOx_AFRH_offset);
    *afrh &= ~(0xfu << 0); *afrh |= (AF7 << 0); // PD8
    *afrh &= ~(0xfu << 4); *afrh |= (AF7 << 4); // PD9


    // 3. Enable uart3 Clk RCC:
    *(RCC_BASE + RCC_APB1LENR_ofs) |= ( 0x1u << 18);

    // 4. Bouad Rate configuration:
    CR1 = UART_BASE_ADDRESS;
    brr = (UART_BASE_ADDRESS + USART_BRR_ofs);

    if(!(*CR1 & (0x1u << 15))){ // check OVER8 from CTR1 - bit 1st
        *brr = USART3_CLK_HZ / baud;
    }else{
        return UART_ERR_PARAM;
    }
    
    //5. Enable USART + TX + RX 
    *CR1 |= (0x1u << 0); // Uart Enable 
    *CR1 |= (0x1u << 2); // Reciver Enable 
    *CR1 |= (0x1u << 3); // Transmiter Enable 


    return UART_OK;
}

void uart_putc(char c){
    volatile uint32_t *isr = UART_BASE_ADDRESS + USART3_ISR_ofs;
    volatile uint32_t *tdr = UART_BASE_ADDRESS + USART_TDR_ofs;
    
    while((*isr & USART3_ISR_TXE) == 0) {} 
    *tdr = (uint32_t) c;
}

void uart_write(const char *s){
    while (*s != '\0') { uart_putc(*s++);}
}


size_t uart_read(uint8_t *buf, size_t max_len){

}
