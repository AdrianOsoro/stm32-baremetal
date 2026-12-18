#include "board.h"
#include "gpio.h"
#include "kprintf.h"
#include "systick.h"
#include <limits.h>
#include <stdint.h>

static volatile uint32_t cb_count;

static void on_tick(void)
{
	cb_count++;
}

int main(void)
{
	board_init();
	systick_set_callback(on_tick);
	kprintf("%d %d %x %s %c %p 100%%\r\n", -42, INT_MIN, 0xBEEF, "ok", 'Z',
		(void *)main);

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
