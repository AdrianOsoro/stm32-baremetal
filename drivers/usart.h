#ifndef USART_H
#define USART_H
#include "stm32f446.h"
#include <stdint.h>
void usart_init(USART_TypeDef *USARTx, uint32_t brr);
void usart_putc(USART_TypeDef *USARTx, char c);
void usart_puts(USART_TypeDef *USARTx, const char *s);
void usart_put_uint(USART_TypeDef *USARTx, uint32_t value, uint32_t base);
void usart_put_hex32(USART_TypeDef *USARTx, uint32_t value);
void usart_put_u32(USART_TypeDef *USARTx, uint32_t value);
#endif //
