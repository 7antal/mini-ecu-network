/*
 * The GPIO has many ports (A, B, C...), and each port has 16 pins (0-15).
 * Each port has one big block of memory, split into registers like MODER,
 * ODR and AFRH. Each register controls all 16 pins of that port, and each
 * pin gets its own small part of the bits. To find a register, use
 * base address + offset. To find a pin inside it, shift by the pin number.
 * When writing, clear only that pin's part first, then set it.
 */
#include "gpio.h"
// RCC_AHB4ENR bit0 GPIO0 clk start, bit1 GPIO1 clk start, bit 3 GPIO3 clk start, ...
#define RCC_AHB4ENR (volatile uint32_t * )(0x58024400 + 0x0E0) //RCC base address + RCC_AHB4ENR offset
#define GPIOA (volatile uint32_t *) 0x58020000
#define GPIOB (volatile uint32_t *) 0x58020400
#define GPIOC (volatile uint32_t *) 0x58020800
#define GPIOD (volatile uint32_t *) 0x58020C00
#define GPIOE (volatile uint32_t *) 0x58021000
#define GPIOx_AFRL_offset 0x20
#define GPIOx_BSRR_offset (0x18 / 4)
#define GPIOx_ODR_offset  (0x14 / 4)
#define GPIOx_IDR_offset  (0x10 / 4)


/*
 Here we Enable the Clk for the specific GPIO and put it on specific mode
    00: Input mode
    01: General purpose output mode
    10: Alternate function mode
    11: Analog mode (reset state)
*/

void gpio_init(gpio_port_t port, uint8_t pin, gpio_mode_t mode){
    volatile uint32_t *gpio;


    gpio = get_gpio(port);
    // gpio = base address of the port
    //      = MODER address (offset 0x00)
    if(gpio == NULL){
        return;
    }

    // ENABLE CLK FOR GPIO port: 1/2/3/4/...
    *RCC_AHB4ENR |= (1u << port );
    
    // clear mode for (pin*2)'th and then set
    * gpio &= ~(3u  << (pin * 2) );
    * gpio |= (mode << (pin * 2) );

}

/* use BSRR (atomic) */
void gpio_write(gpio_port_t port, uint8_t pin, bool level) { 
    volatile uint32_t *gpio = get_gpio(port);
    if(gpio == NULL){
        return;
    }
    
    if(level)
        *(gpio + GPIOx_BSRR_offset) =  ( 1u << pin);
    else
        *(gpio + GPIOx_BSRR_offset) =  ( 1u << (pin+16));
    
}

void gpio_toggle(gpio_port_t port, uint8_t pin){
    volatile uint32_t *gpio_ODR;
    volatile uint32_t *gpio_BSRR;
    volatile uint32_t *gpio = get_gpio(port);
    if(gpio == NULL){
        return ;
    }

    gpio_ODR  = (gpio + GPIOx_ODR_offset);
    gpio_BSRR = (gpio + GPIOx_BSRR_offset);

    if( (*gpio_ODR) & (1u << pin))
        *(gpio_BSRR) = ( 1u << (pin+16));
    else
        *(gpio_BSRR) =  ( 1u << pin);
}

bool gpio_read(gpio_port_t port, uint8_t pin){
    volatile uint32_t *gpio_IDR;
    volatile uint32_t *gpio = get_gpio(port);
    if(gpio == NULL){
        return false;
    }

    gpio_IDR = gpio + (GPIOx_IDR_offset);
    
    return (*gpio_IDR & (1u << pin));
}


volatile uint32_t * get_gpio(gpio_port_t port){
     switch (port)
    {
    case GPIO_PORT_A:
        return GPIOA;
    case GPIO_PORT_B:
        return GPIOB;
    case GPIO_PORT_C:
        return GPIOC;
    case GPIO_PORT_D:
        return GPIOD;
    case GPIO_PORT_E:
        return GPIOE;
    default:
        return NULL;
    }
}