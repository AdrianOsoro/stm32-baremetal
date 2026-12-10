#include "gpio.h"
#include "../include/stm32f446.h"

#define LED_PIN 5

void gpio_led_init(void) {
  uint32_t moder = GPIOA_MODER;
  moder &= ~(3UL << (LED_PIN * 2));
  moder |= (1UL << (LED_PIN * 2));
  GPIOA_MODER = moder;
}

void gpio_led_on(void) { GPIOA_BSRR = (1UL << LED_PIN); }
void gpio_led_off(void) { GPIOA_BSRR = (1UL << (LED_PIN + 16)); }
