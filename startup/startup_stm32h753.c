/* Startup code for STM32H753 (Cortex-M7), written in C.
 * 1. Vector table: first word = initial stack pointer, then exception/IRQ handlers.
 * 2. Reset_Handler: copy .data FLASH->RAM, zero .bss, call main(). */
#include <stdint.h>

extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss, _estack;
extern int main(void);

void Reset_Handler(void);
void Default_Handler(void) { for (;;) { } }   /* unexpected IRQ: park here (set a breakpoint) */

/* Weak aliases: define a function with the same name in your driver to override. */
#define WEAK_ALIAS __attribute__((weak, alias("Default_Handler")))
void NMI_Handler(void)          WEAK_ALIAS;
void HardFault_Handler(void)    WEAK_ALIAS;
void MemManage_Handler(void)    WEAK_ALIAS;
void BusFault_Handler(void)     WEAK_ALIAS;
void UsageFault_Handler(void)   WEAK_ALIAS;
void SVC_Handler(void)          WEAK_ALIAS;
void DebugMon_Handler(void)     WEAK_ALIAS;
void PendSV_Handler(void)       WEAK_ALIAS;
void SysTick_Handler(void)      WEAK_ALIAS;
/* Peripheral IRQs used in this project (numbers from RM0433 vector table) */
void FDCAN1_IT0_IRQHandler(void) WEAK_ALIAS;   /* IRQ 19 */
void FDCAN1_IT1_IRQHandler(void) WEAK_ALIAS;   /* IRQ 21 */
void USART3_IRQHandler(void)     WEAK_ALIAS;   /* IRQ 39 */

#define IRQ(n) (16 + (n))   /* first 16 entries are core exceptions */

__attribute__((section(".isr_vector"), used))
void (* const vector_table[16 + 150])(void) = {
    [0]  = (void (*)(void))(&_estack),
    [1]  = Reset_Handler,
    [2]  = NMI_Handler,
    [3]  = HardFault_Handler,
    [4]  = MemManage_Handler,
    [5]  = BusFault_Handler,
    [6]  = UsageFault_Handler,
    [11] = SVC_Handler,
    [12] = DebugMon_Handler,
    [14] = PendSV_Handler,
    [15] = SysTick_Handler,
    [IRQ(0) ... IRQ(149)] = Default_Handler,
    [IRQ(19)] = FDCAN1_IT0_IRQHandler,
    [IRQ(21)] = FDCAN1_IT1_IRQHandler,
    [IRQ(39)] = USART3_IRQHandler,
};

void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) { *dst++ = *src++; }   /* .data: initialised globals */
    for (dst = &_sbss; dst < &_ebss; ) { *dst++ = 0; }   /* .bss: zeroed globals */

    main();
    for (;;) { }   /* main must never return in firmware */
}
