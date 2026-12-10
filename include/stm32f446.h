#ifndef STM32F446_H
#define STM32F446_H

#include <stdint.h>

#define RCC_BASE 0x40023800UL
#define GPIOA_BASE 0x40020000UL

#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x30UL))
#define GPIOA_MODER (*(volatile uint32_t *)(GPIOA_BASE + 0x00UL))
#define GPIOA_BSRR (*(volatile uint32_t *)(GPIOA_BASE + 0x18UL))

#define GPIOAEN (1UL << 0)

#endif
