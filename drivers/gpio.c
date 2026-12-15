#include "gpio.h"
#include "stm32f446.h"

#define LED_PIN 5

void gpio_led_init(void) {
  uint32_t moder = GPIOA->MODER;
  moder &= ~(3UL << (LED_PIN * 2));
  moder |= (1UL << (LED_PIN * 2));
  GPIOA->MODER = moder;
}

void gpio_led_on(void) { GPIOA->BSRR = (1UL << LED_PIN); }
void gpio_led_off(void) { GPIOA->BSRR = (1UL << (LED_PIN + 16)); }

void gpio_set_mode(GPIO_TypeDef *GPIOx, uint32_t pin, gpio_mode_t mode) {
  uint32_t moder = GPIOx->MODER;
  moder &= ~(3UL << (pin * 2));           /* clear the pin's 4 bytes field */
  moder |= ((uint32_t)mode << (pin * 2)); /* write the mode */
  GPIOx->MODER = moder;
}

void gpio_set_af(GPIO_TypeDef *GPIOx, uint32_t pin, uint32_t af) {
  /* pins 0-7 in AF[0] (AFRL), pins 8-15 in AF[1] (AFRH), 4 bits per pin */
  uint32_t afr = GPIOx->AF[pin / 8];  /* AF[0 or 1] */
  afr &= ~(0xFUL << ((pin % 8) * 4)); /* clear the pin's 4-bit field */
  afr |= (af << ((pin % 8) * 4));     /* write the AF number */
  GPIOx->AF[pin / 8] = afr;
}
