#include "usart.h"
#include "stm32f446.h"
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
  USARTx->DR = (uint8_t)c;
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
