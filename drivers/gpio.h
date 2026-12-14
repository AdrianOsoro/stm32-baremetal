#ifndef GPIO_H
#define GPIO_H
#include "stm32f446.h"
typedef enum {
  GPIO_MODE_INPUT = 0,
  GPIO_MODE_OUTPUT = 1,
  GPIO_MODE_AF = 2,
  GPIO_MODE_ANALOG = 3,
} gpio_mode_t;

void gpio_set_mode(GPIO_TypeDef *, uint32_t, gpio_mode_t);
void gpio_set_af(GPIO_TypeDef *, uint32_t, uint32_t);
void gpio_led_init(void);
void gpio_led_on(void);
void gpio_led_off(void);
#endif
