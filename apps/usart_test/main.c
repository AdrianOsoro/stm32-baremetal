#include "board.h"
#include "stm32f446.h"
#include "usart.h"
#include <stdint.h>

static void want(const char *expected) {
  usart_puts(USART2, "want ");
  usart_puts(USART2, expected);
  usart_puts(USART2, "  got ");
}

static void end_line(void) { usart_puts(USART2, "\r\n"); }

int main(void) {
  board_init();

  usart_puts(USART2, "\r\n--- usart_test start ---\r\n");

  /* decimal */
  want("0");
  usart_put_u32(USART2, 0);
  end_line();
  want("7");
  usart_put_u32(USART2, 7);
  end_line();
  want("10");
  usart_put_u32(USART2, 10);
  end_line();
  want("1000");
  usart_put_u32(USART2, 1000);
  end_line();
  want("4294967295");
  usart_put_u32(USART2, 4294967295UL);
  end_line();

  /* hex */
  want("0x0");
  usart_put_hex32(USART2, 0);
  end_line();
  want("0x3E7F");
  usart_put_hex32(USART2, 0x3E7F);
  end_line();
  want("0xDEADBEEF");
  usart_put_hex32(USART2, 0xDEADBEEF);
  end_line();
  want("0xFFFFFFFF");
  usart_put_hex32(USART2, 0xFFFFFFFF);
  end_line();

  /* other bases */
  want("101");
  usart_put_uint(USART2, 5, 2);
  end_line();
  want("11111111111111111111111111111111");
  usart_put_uint(USART2, 0xFFFFFFFF, 2);
  end_line();

  /* invalid bases: should print nothing */
  want("");
  usart_put_uint(USART2, 42, 1);
  end_line();
  want("");
  usart_put_uint(USART2, 42, 17);
  end_line();

  /* live register */
  want("0x10007 or 0x7");
  usart_put_hex32(USART2, STK->CTRL);
  end_line();

  usart_puts(USART2, "--- usart_test end ---\r\n");

  while (1) {
    //__asm volatile("wfi"); /* wait for interrupt, sleep until the the next IRQ
    //*/
  }
}
