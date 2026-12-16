#include "board.h"
#include "gpio.h"
#include "stm32f446.h"
#include "systick.h"
#include "usart.h"
#include "kprintf.h"

static void board_console_putc(char c)
{
	usart_putc(USART2, c);
}

void board_init(void)
{
	/* clocks */
	RCC->AHB1ENR |= (1UL << 0); /* GPIOA */
	RCC->APB1ENR |= (1UL << 17); /* USART2 */

	/* PA5 = LED */
	gpio_set_mode(GPIOA, 5, GPIO_MODE_OUTPUT);

	/* PA2 = USART2_TX, PA3 = USART2_RX, both AF7 (wired to the ST-LINK VCP) */
	gpio_set_mode(GPIOA, 2, GPIO_MODE_AF);
	gpio_set_mode(GPIOA, 3, GPIO_MODE_AF);
	gpio_set_af(GPIOA, 2, 7);
	gpio_set_af(GPIOA, 3, 7);

	usart_init(USART2, 0x8B); /* 115200 @ 16 MHz HSI */
	systick_init(); /* 1 ms tick */

	kprintf_set_output(board_console_putc);
}
