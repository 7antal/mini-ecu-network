#include "systick.h"

/* TODO: volatile ms_ticks counter + SysTick_Handler(void) */
static volatile uint32_t ms_ticks; 
void systick_init(){
    
    *SYST_RVR = SYSTICK_CLK_HZ / 1000 - 1; 
    *SYST_CVR = 0; // Reset current

    *SYST_CSR |= (1u << 1);  // TICKINT: turn ON TICKINT exeption requst - bit 1st
    *SYST_CSR |= (1u << 2);  // CLKSOURCE: set clk source processor - bit 2nd
    *SYST_CSR |= (1u << 0);  // ENABLE:  Enable systick - bit 0
}

void delay_ms(uint32_t delay){
    volatile uint32_t start = ms_ticks;
    while ((ms_ticks - start) < delay){}
}

void SysTick_Handler(void) { ms_ticks++; }