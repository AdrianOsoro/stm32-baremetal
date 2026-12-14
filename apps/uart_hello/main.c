#include "gpio.h"
#include "stm32f446.h"
#include "usart.h"
#include <stdint.h>

static void delay(uint32_t n) {
  for (volatile uint32_t i = 0; i < n; ++i) {
  }
}

static void board_init(void) {
  /* clocks */
  RCC->AHB1ENR |= (1UL << 0);  /* GPOIA */
  RCC->APB1ENR |= (1UL << 17); /* USART2 */

  /* PA5 = LED */
  gpio_set_mode(GPIOA, 5, GPIO_MODE_OUTPUT);

  /* PA2 = USART2_TX, PA3 USART_RX, BOTH AF = 7 */
  gpio_set_mode(GPIOA, 2, GPIO_MODE_AF);
  gpio_set_mode(GPIOA, 3, GPIO_MODE_AF);
  gpio_set_af(GPIOA, 2, 7);
  gpio_set_af(GPIOA, 3, 7);
}

int main(void) {
  board_init();
  usart_init(USART2, 0x8B);
  while (1) {
    usart_puts(USART2, "hello\r\n");
    gpio_led_on();
    delay(500000);
    gpio_led_off();
    delay(500000);
  }
}
