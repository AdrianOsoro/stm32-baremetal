#include "board.h"
#include "kprintf.h"
#include "stm32f446.h"

static void want(const char *expected)
{
	kprintf("want %s  got ", expected);
}

static void end_line(void)
{
	kprintf("\r\n");
}

int main(void)
{
	board_init();

	kprintf("\r\n--- usart_test start ---\r\n");

	/* decimal */
	want("0");
	kput_u32(0);
	end_line();
	want("7");
	kput_u32(7);
	end_line();
	want("10");
	kput_u32(10);
	end_line();
	want("1000");
	kput_u32(1000);
	end_line();
	want("4294967295");
	kput_u32(4294967295u);
	end_line();

	/* hex */
	want("0x0");
	kput_hex32(0);
	end_line();
	want("0x3E7F");
	kput_hex32(0x3E7F);
	end_line();
	want("0xDEADBEEF");
	kput_hex32(0xDEADBEEF);
	end_line();
	want("0xFFFFFFFF");
	kput_hex32(0xFFFFFFFF);
	end_line();

	/* other bases */
	want("101");
	kput_uint(5, 2);
	end_line();
	want("11111111111111111111111111111111");
	kput_uint(0xFFFFFFFF, 2);
	end_line();

	/* invalid bases: should print nothing */
	want("");
	kput_uint(42, 1);
	end_line();
	want("");
	kput_uint(42, 17);
	end_line();

	/* live register */
	want("0x10007 or 0x7");
	kput_hex32(STK->CTRL);
	end_line();

	kprintf("--- usart_test end ---\r\n");

	while (1) {
		//__asm volatile("wfi"); /* wait for interrupt, sleep until the the next IRQ
		//*/
	}
}
