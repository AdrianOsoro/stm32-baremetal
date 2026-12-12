#include "rcc.h"
#include "stm32f446.h"

void rcc_enable_gpioa(void) {
  RCC->AHB1ENR |= GPIOAEN;
  (void)RCC->AHB1ENR; /* read-back: wait for the bus write before using GPIOA */
}
