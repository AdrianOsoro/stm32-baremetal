#include <stdint.h>

// 1. symbols defined by the linker script
extern uint32_t _sidata; /* lma of .data (flash) */
extern uint32_t _sdata;  /* vma start of .data (ram) */
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;
extern uint32_t _estack;

int main(void);

/* 2. Handler declarations */
void Reset_Handler(void);
void Default_Handler(void);

/* Weak alias
 * for core system exceptions,
 * Using default handlers unless osmeone writes a real one*/
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void) __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

/* 3. vector table */
__attribute__((section(".isr_vector"), used)) const uint32_t vector_table[] = {
    (uint32_t)&_estack,      /* initial MSP */
    (uint32_t)Reset_Handler, /* reset handler */
    (uint32_t)NMI_Handler,
    (uint32_t)HardFault_Handler,
    (uint32_t)MemManage_Handler,
    (uint32_t)BusFault_Handler,
    (uint32_t)UsageFault_Handler,
    0,
    0,
    0,
    0,
    (uint32_t)SVC_Handler,
    (uint32_t)DebugMon_Handler,
    0,
    (uint32_t)PendSV_Handler,
    (uint32_t)SysTick_Handler,
};

/* Reset_handler */
void Reset_Handler(void) {
  uint32_t *src = &_sidata;
  uint32_t *dst = &_sdata;

  /* 1. copy lma of .data to vma of .data for each int */
  while (dst < &_edata) {
    *dst++ = *src++;
  }

  /* 2. initialise .bss region to zero */
  dst = &_sbss;
  while (dst < &_ebss) {
    *dst++ = 0;
  }

  main();

  /* if main ever returns stop here */
  while (1) {
  }
}

/* Default_Handler */
void Default_Handler(void) {
  while (1) {
  }
}
