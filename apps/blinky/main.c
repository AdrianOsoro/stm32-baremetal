#include "gpio.h"
#include "rcc.h"
#include <stdint.h>

static void delay(uint32_t n) {
  for (volatile uint32_t i = 0; i < n; ++i) {
  }
}

int main(void) {
  rcc_enable_gpioa();
  gpio_led_init();

  while (1) {
    gpio_led_on();
    delay(250000);
    gpio_led_off();
    delay(250000);
  }
}
