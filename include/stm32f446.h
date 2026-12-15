#ifndef STM32F446_H
#define STM32F446_H

#include <stddef.h>
#include <stdint.h>

/* GPIO defines */
#define GPIOA_BASE 0x40020000UL
#define GPIOB_BASE 0x40020400UL
#define GPIOC_BASE 0x40020800UL
#define GPIOD_BASE 0x40020C00UL
#define GPIOE_BASE 0x40021000UL
#define GPIOF_BASE 0x40021400UL
#define GPIOG_BASE 0x40021800UL
#define GPIOH_BASE 0x40021C00UL

typedef struct {
  volatile uint32_t MODER; // offset 0x00
  volatile uint32_t OTYPER;
  volatile uint32_t OSPEEDR;
  volatile uint32_t PUPDR;
  volatile uint32_t IDR;
  volatile uint32_t ODR;
  volatile uint32_t BSRR;
  volatile uint32_t LCKR;
  volatile uint32_t AF[2];
} GPIO_TypeDef;

_Static_assert(offsetof(GPIO_TypeDef, ODR) == 0x14, "GPIO ODR offset");
_Static_assert(offsetof(GPIO_TypeDef, BSRR) == 0x18, "GPIO BSRR offset");
_Static_assert(offsetof(GPIO_TypeDef, AF) == 0x20, "GPIO AFR offset");

#define GPIOA ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB ((GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC ((GPIO_TypeDef *)GPIOC_BASE)
#define GPIOD ((GPIO_TypeDef *)GPIOD_BASE)
#define GPIOE ((GPIO_TypeDef *)GPIOE_BASE)
#define GPIOF ((GPIO_TypeDef *)GPIOF_BASE)
#define GPIOG ((GPIO_TypeDef *)GPIOG_BASE)
#define GPIOH ((GPIO_TypeDef *)GPIOH_BASE)

/* RCC defines */
#define RCC_BASE 0x40023800UL

typedef struct {
  volatile uint32_t CR;
  volatile uint32_t PLLCFGR;
  volatile uint32_t CFGR;
  volatile uint32_t CIR;
  volatile uint32_t AHB1RSTR;
  volatile uint32_t AHB2RSTR;
  volatile uint32_t AHB3RSTR;
  uint32_t RESERVED0;
  volatile uint32_t APB1RSTR;
  volatile uint32_t APB2RSTR;
  uint32_t RESERVED1[2];
  volatile uint32_t AHB1ENR; // 0x30
  volatile uint32_t AHB2ENR; // 0x34
  volatile uint32_t AHB3ENR; // 0x38
  uint32_t RESERVED2;        // 0x3C
  volatile uint32_t APB1ENR; // 0x40
  volatile uint32_t APB2ENR; // 0x44
} RCC_TypeDef;

_Static_assert(offsetof(RCC_TypeDef, AHB1ENR) == 0x30, "AHB1ENR");
_Static_assert(offsetof(RCC_TypeDef, APB1ENR) == 0x40, "APB1ENR");
_Static_assert(offsetof(RCC_TypeDef, APB2ENR) == 0x44, "APB2ENR");

#define RCC ((RCC_TypeDef *)RCC_BASE)

/* USART defines */
#define USART2_BASE 0x40004400UL

typedef struct {
  volatile uint32_t SR;
  volatile uint32_t DR;
  volatile uint32_t BRR;
  volatile uint32_t CR1;
  volatile uint32_t CR2;
  volatile uint32_t CR3;
  volatile uint32_t GTPR;
} USART_TypeDef;

_Static_assert(offsetof(USART_TypeDef, BRR) == 0x08, "USART BRR offset");
_Static_assert(offsetof(USART_TypeDef, GTPR) == 0x18, "USART GTPR offset");

#define USART2 ((USART_TypeDef *)USART2_BASE)

#define STK_BASE 0xE000E010UL

typedef struct {
  volatile uint32_t CTRL;
  volatile uint32_t LOAD;
  volatile uint32_t VAL;
  volatile uint32_t CALIB;
} STK_TypeDef;

_Static_assert(offsetof(STK_TypeDef, LOAD) == 0x04, "STK LOAD offset");
_Static_assert(offsetof(STK_TypeDef, VAL) == 0x08, "STK VAL offset");
_Static_assert(offsetof(STK_TypeDef, CALIB) == 0x0C, "STK CALIB offset");

#define STK ((STK_TypeDef *)STK_BASE)

/* Old macros, would need to remove later. */
#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x30UL))
#define GPIOA_MODER (*(volatile uint32_t *)(GPIOA_BASE + 0x00UL))
#define GPIOA_BSRR (*(volatile uint32_t *)(GPIOA_BASE + 0x18UL))

#define GPIOAEN (1UL << 0)

#endif
