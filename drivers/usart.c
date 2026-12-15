#include "usart.h"
#include "stm32f446.h"
#include <stddef.h>
#include <stdint.h>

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

void usart_put_u32(USART_TypeDef *USARTx, uint32_t value) {
  /* count digits */
  uint32_t temp = value;
  size_t len = (temp == 0) ? 1 : 0;
  while (temp > 0) {
    temp /= 10;
    len++;
  }

  /* fill from the right: last digit goes in the last slot*/
  char buf[10]; /* max uint32 = 4294967295 = 10 digits */
  for (size_t i = len; i > 0; i--) {
    buf[i - 1] = (char)('0' + value % 10);
    value /= 10;
  }

  /* send left to right */
  for (size_t i = 0; i < len; ++i) {
    usart_putc(USARTx, buf[i]);
  }
}
