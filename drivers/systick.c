#include "systick.h"
#include "stm32f446.h"
#include <stddef.h>
#include <stdint.h>

static volatile uint32_t ticks = 0;
static void (*volatile tick_cb)(void) = NULL; /* volatile pointer */

void systick_init(void) {
  /* 1 ms at 16 MHz: 16000 - 1 = 0x3E7F */
  STK->LOAD = 16000 - 1;
  /* any write clears VAL */
  STK->VAL = 0;
  /* done last so it doesn't start before being configured:
   * bit 0 counter enable, bit 1 SysTick exception, bit 2 processor clock */
  STK->CTRL = 7UL;
}

void systick_set_callback(void (*fn)(void)) { tick_cb = fn; }

void SysTick_Handler(void) {
  ticks++;
  void (*cb)(void) = tick_cb;
  if (cb)
    cb();
}

uint32_t millis(void) { return ticks; }

void delay_ms(uint32_t ms) {
  uint32_t start = millis();
  while ((millis() - start) < ms) {
  }
}
void delay_until(uint32_t deadline) {
  while (((int32_t)(millis() - deadline)) < 0) {
  }
}
