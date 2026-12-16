#include "kprintf.h"
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

static void (*kprintf_out)(char c);

void kprintf_set_output(void (*out)(char c)) { kprintf_out = out; }

static int kputc(char c) {

  if (kprintf_out == NULL) {
    return 0;
  }
  kprintf_out(c);
  return 1;
}

static int kputs(const char *s) {
  int count = 0;

  while (*s)
    count += kputc(*s++);

  return count;
}

static int put_digits(uint32_t value, uint32_t base, const char *digits) {

  char buf[32]; /* worst case: base 2, 32 bits */
  uint32_t i = 0;
  int count = 0;

  if (base < 2 || base > 16) {
    return 0; /* digits[] only covers 2...16 */
  }

  do {
    buf[i++] = digits[value % base];
    value /= base;
  } while (value != 0);

  while (i != 0) {
    /* send buf contents in reverse order */
    count += kputc(buf[--i]);
  }
  return count;
}

int kput_uint(uint32_t value, uint32_t base) {
  /* call put_digits to get base set */
  return put_digits(value, base, "0123456789ABCDEF");
}

int kput_u32(uint32_t value) { return kput_uint(value, 10); }

int kput_hex32(uint32_t value) {
  int count = (uint32_t)kputs("0x");
  return count + kput_uint(value, 16);
}

int kprintf(const char *fmt, ...) {
  va_list args; /* Declare state tracker "argument tracker" on stack */
  int count = 0;

  va_start(args,
           fmt); /* Point to the first argument after fmt(initialise args) */

  while (*fmt) {
    int n;

    if (*fmt != '%') {
      n = kputc(*fmt++); /* advance the pointer but read previous character */
    } else {
      ++fmt; /* skip the format specifier "%" */
      if (*fmt == '\0') {
        count += kputc('%');
        break; /* exit while loop (we are not inside switch yet) */
      }
      char spec = *fmt++; /* advance pointer, read previous char to spec
     coversion character d, u, x .... */

      switch (spec) {
      case 'c':
        n = kputc(
            (char)va_arg(args, int)); /* retrieve current arg and advance */
        break;

      case 's': {
        const char *s =
            va_arg(args, char *); /* retrieve current arg and advance pointer
                                     (void *) works too */
        if (s != NULL) {
          n = kputs(s);
        } else {
          n = kputs("NULL");
        }
        break;
      }
      case 'd': {
        int v = va_arg(args, int);        /* v= -42 */
        uint32_t magnitude = (uint32_t)v; /* maginutude = 4294967254 */
        n = 0;

        if (v < 0) {
          n = kputc('-');
          magnitude = 0u - magnitude; /* magnitude = 42 */
        }
        n += kput_u32(magnitude);
        break;
      }

      /*
       * va_arg exception (C11 7.16.1.1):
       * an argument passed as char * may be read with va_arg(args, void *),
       * and one passed as void * may be read with va_arg(args, char *).
       * Only this pair (void * and character pointers), and only in va_arg.
       * Any other type mismatch in va_arg is undefined behaviour.
       */
      case 'p': {
        void *p = va_arg(args, void *);
        n = kput_hex32((uint32_t)(uintptr_t)p);
        break;
      }
      case 'u':
        n = kput_u32(va_arg(args, unsigned int));
        break;

      case 'x':
        n = kput_uint(va_arg(args, unsigned int), 16);
        break;

      case '%':
        n = kputc('%');
        break;

      default:
        n = kputc('%');
        n += kputc(spec);
        break;
      }
    }

    count += n;
  }
  va_end(args);
  return count;
}
