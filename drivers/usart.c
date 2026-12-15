#include "usart.h"
#include "stm32f446.h"
#include <stdint.h>

static const char digits[] = "0123456789ABCDEF";

void usart_init(USART_TypeDef *USARTx, uint32_t brr) {
  /* write UE bit in USART_CR1  and define word length*/
  USARTx->CR1 |= (1UL << 13);
  USARTx->CR1 &= ~(1UL << 12); /* M = 0: 8 data bits */

  /* program no of stop bits in USART_CR2 */
  USARTx->CR2 &= ~(3UL << 12); /* clear bits 12 and 13 */

  /* Setting DMA for multibuffer skipped temporarily */

  /* set brr */
  USARTx->BRR = brr; /* 0x8 manitisa, 0xB fraction */

  /* TE bit */
  USARTx->CR1 |= (1UL << 3);
}

void usart_putc(USART_TypeDef *USARTx, char c) {
  /* TXE check
   * 0: data not transferred to shift register
   * 1: data transferred to shift register */
  while (!(USARTx->SR & (1UL << 7))) {
  }
  USARTx->DR = c;
}
void usart_puts(USART_TypeDef *USARTx, const char *s) {
  while (*s) {
    usart_putc(USARTx, *s++);
  }
  /* TC check
   * 0: Transmission not complete
   * 1: Transmission complete */
  while (!(USARTx->SR & (1UL << 6)))
    ;
}

void usart_put_uint(USART_TypeDef *USARTx, uint32_t value, uint32_t base) {
  if (base < 2 || base > 16) {
    return; /* digits[] only covers 2...16 */
  }

  char buf[32]; /* worst case: base 2, 32 bits */
  int i = 0;
  do {
    buf[i++] = digits[value % base];
    value /= base;
  } while (value > 0);

  while (i > 0) {
    usart_putc(USARTx, buf[--i]);
  }
}

void usart_put_u32(USART_TypeDef *USARTx, uint32_t value) {
  usart_put_uint(USARTx, value, 10);
}

void usart_put_hex32(USART_TypeDef *USARTx, uint32_t value) {
  usart_puts(USARTx, "0x");
  usart_put_uint(USARTx, value, 16);
}
