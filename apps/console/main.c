#include "board.h"
#include "gpio.h"
#include "systick.h"
#include "usart.h"
#include <stdint.h>

int main(void) {
  board_init();

  uint32_t next = millis();
  while (1) {
    usart_puts(USART2, "ms=");
    usart_put_u32(USART2, millis());
    usart_puts(USART2, "\r\n");

    next += 500;
    gpio_led_on();
    delay_until(next);

    next += 500;
    gpio_led_off();
    delay_until(next);
  }
}
