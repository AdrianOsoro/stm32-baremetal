#include <stdint.h>

#define RCC_BASE 0x40023800UL
#define GPIOA_BASE 0x40020000UL

#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x30UL))
#define GPIOA_MODER (*(volatile uint32_t *)(GPIOA_BASE + 0x00UL))
#define GPIO_BSRR (*(volatile uint32_t *)(GPIOA_BASE + 0x18UL))

#define GPIOAEN (1UL << 0) /* shift 1 left once to enable clock */
#define LED_PIN 5

void clock_enable(void) {
  /* Enable clock */
  RCC_AHB1ENR |= GPIOAEN;
  (void)RCC_AHB1ENR; /* Make CPU wait until previous bus write completes
                        (read-back) wait for the clock to take effect*/
}

void set_mode(void) {
  uint32_t moder = GPIOA_MODER; /* read */

  moder &= ~(3UL << (LED_PIN * 2)); /* clear bits 11 and 10 */
  moder |= (1UL << (LED_PIN * 2));  /* 01 = output */
  GPIOA_MODER = moder;              /* write */
}

static void delay(uint32_t n) {
  for (volatile uint32_t i = 0; i < n; ++i) {
  }
}

int main(void) {
  clock_enable(); /* power the port first */
  set_mode();     /* configure, once before the loop */

  while (1) {
    GPIO_BSRR = (1UL << LED_PIN); /* on: 0x00000020 */
    delay(500000);
    GPIO_BSRR = (1UL << (LED_PIN + 16)); /* off: 0x00200000 */
    delay(500000);
  }

  /* Should never return */
  return 0;
};
