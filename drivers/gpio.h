/* GPIO driver API - Week 1. YOU implement drivers/gpio.c.
 * NUCLEO-H753ZI LEDs in Renode: green PB0, yellow PE1, red PB14. */
#ifndef GPIO_H
#define GPIO_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define RCC_BASE          ((volatile uint32_t *) 0x58024400u)
#define RCC_APB1LENR_ofs  (0x0E8u / 4)

typedef enum { GPIO_PORT_A = 0, GPIO_PORT_B, GPIO_PORT_C, GPIO_PORT_D, GPIO_PORT_E } gpio_port_t;
typedef enum { GPIO_MODE_INPUT = 0, GPIO_MODE_OUTPUT = 1, GPIO_MODE_AF = 2, GPIO_MODE_ANALOG = 3 } gpio_mode_t;

void gpio_init(gpio_port_t port, uint8_t pin, gpio_mode_t mode);
void gpio_write(gpio_port_t port, uint8_t pin, bool level);   /* use BSRR (atomic) */
void gpio_toggle(gpio_port_t port, uint8_t pin);
bool gpio_read(gpio_port_t port, uint8_t pin);
volatile uint32_t * get_gpio(gpio_port_t port);
#endif
