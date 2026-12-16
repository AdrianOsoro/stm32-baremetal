#include "board.h"
#include "gpio.h"
#include "kprintf.h"
#include "systick.h"
#include "usart.h"
#include <limits.h>
#include <stdint.h>

/* adapter wrapper */
static void console_putc(char c) { usart_putc(USART2, c); }

int main(void) {
  board_init();
  kprintf_set_output(console_putc);
  kprintf("%d %d %x %s %c %p 100%%\r\n", -42, INT_MIN, 0xBEEF, "ok", 'Z',
          (void *)console_putc);

  uint32_t next = millis();

  while (1) {
    kprintf("ms=%u\r\n", (unsigned int)millis());

    next += 500;
    gpio_led_on();
    delay_until(next);

    next += 500;
    gpio_led_off();
    delay_until(next);
  }
}
