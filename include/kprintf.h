#ifndef KPRINTF_H
#define KPRINTF_H

#include <stdint.h>

void kprintf_set_output(void (*out)(char c));

int kput_uint(uint32_t value, uint32_t base);
int kput_u32(uint32_t value);
int kput_hex32(uint32_t value);
int kprintf(const char *fmt, ...);

#endif
