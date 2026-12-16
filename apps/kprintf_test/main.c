#include <limits.h>
#include <stddef.h>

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
	int n;

	board_init();

	kprintf("\r\n--- kprintf_test start ---\r\n");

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

	/* kprintf: %d */
	want("0");
	kprintf("%d", 0);
	end_line();
	want("-42");
	kprintf("%d", -42);
	end_line();
	want("-2147483648");
	kprintf("%d", INT_MIN);
	end_line();
	want("2147483647");
	kprintf("%d", INT_MAX);
	end_line();

	/* kprintf: %u, %x */
	want("4294967295");
	kprintf("%u", 4294967295u);
	end_line();
	want("BEEF");
	kprintf("%x", 0xBEEFu);
	end_line();
	want("0");
	kprintf("%x", 0u);
	end_line();

	/* kprintf: %s, %c */
	want("ok");
	kprintf("%s", "ok");
	end_line();
	want("NULL");
	kprintf("%s", (char *)NULL);
	end_line();
	want("Z");
	kprintf("%c", 'Z');
	end_line();

	/* kprintf: % handling */
	want("100%");
	kprintf("100%%");
	end_line();
	want("50%");
	kprintf("50%");
	end_line();
	want("%q");
	kprintf("%q");
	end_line();

	/* return values: characters printed */
	want("[abc] n=5");
	n = kprintf("[abc]");
	kprintf(" n=%d", n);
	end_line();
	want("0xFF n=4");
	n = kput_hex32(0xFF);
	kprintf(" n=%d", n);
	end_line();

	kprintf("--- kprintf_test end ---\r\n");

	while (1) {
	}
}
