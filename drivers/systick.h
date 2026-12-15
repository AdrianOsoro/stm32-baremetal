#ifndef SYSTICK_H
#define SYSTICK_H
#include <stdint.h>

void systick_init(void);
void systick_set_callback(void (*fn)(void));
void delay_ms(uint32_t ms);
uint32_t millis(void);
void delay_until(uint32_t deadline);
#endif
