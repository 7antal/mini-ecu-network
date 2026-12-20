/* SysTick driver - 1 ms system tick + delay_ms().
 * Reference: PM0253 (Cortex-M7 programming manual), SysTick timer. */
#ifndef SYSTICK_H
#define SYSTICK_H
#include <stdint.h>

#define SYST_CSR ((volatile uint32_t *) 0xE000E010u)   /* control and status */
#define SYST_RVR ((volatile uint32_t *) 0xE000E014u)   /* reload value (LOAD) */
#define SYST_CVR ((volatile uint32_t *) 0xE000E018u)   /* current value (VAL) */

#define SYSTICK_CLK_HZ  96000000u

void systick_init(void);  
void delay_ms(uint32_t delay);

#endif
