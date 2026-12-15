#include "gpio.h"
#include "stm32f446.h"
#include "systick.h"
#include "usart.h"
#include <stdint.h>

static volatile uint32_t cb_count = 0;
static void on_tick(void) { cb_count++; }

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
  systick_init();
  systick_set_callback(on_tick);

  /* edge cases, printed once */
  uint32_t tests[] = {0, 7, 10, 1000, 4294967295UL};
  for (size_t i = 0; i < sizeof tests / sizeof tests[0]; i++) {
    usart_put_u32(USART2, tests[i]);
    usart_puts(USART2, "\r\n");
  }

  uint32_t next = millis(); /* schedule starts now */

  while (1) {
    usart_puts(USART2, "ms=");
    usart_put_u32(USART2, millis());
    usart_puts(USART2, "\r\n");

    /* Advance the deadline before doing the work */
    next += 500;
    gpio_led_on();
    delay_until(next);

    next += 500;
    gpio_led_off();
    delay_until(next);
  }
}
