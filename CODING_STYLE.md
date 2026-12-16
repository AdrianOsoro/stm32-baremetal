# stm32-baremetal coding standard

Based on the Linux kernel's `Documentation/process/coding-style.rst`,
adapted for bare-metal C on the STM32F446 (no HAL, no libopencm3).

## 1. Types

| What | Type |
| --- | --- |
| Register fields, peripheral structs, hardware layouts | `volatile uint32_t` (or `uint8_t`/`uint16_t` where the hardware is that wide) |
| Data whose exact width matters: ticks, addresses-as-data, baud divisors, protocol fields, values being bit-manipulated | `uint8_t` … `uint64_t` / `int8_t` … `int64_t` |
| Counts, loop indices, ordinary integers | `int` (`unsigned int` only when the value can never be negative and you are doing bit/modulo arithmetic on it) |
| Sizes and lengths of objects in memory | `size_t` |
| An address stored as a number | `uintptr_t` |
| True/false | `bool` (`<stdbool.h>`) |

Rules:

- Pick the type once, where the value is born, so no casts are needed along the
  way. A cast must mean something; never cast just to silence a warning.
- No signed/unsigned mixing in comparisons.
- Wrap-safe time comparisons: `(int32_t)(millis() - deadline) >= 0`.

## 2. Typedefs

- `typedef` is allowed **only in peripheral headers** (e.g.
  `include/stm32f446.h`, for register-overlay structs such as `USART_TypeDef`).
- Everywhere else, write types out in full:
  - `struct foo`, `enum bar`, never a typedef alias.
  - Function pointers written out: `void (*cb)(void)`, `void (*out)(char c)`.
    No typedef'd callback types.
- Using a peripheral-header typedef (e.g. `USART_TypeDef *`) in drivers and apps
  is fine.

## 3. Functions

- Functions that perform an action and can fail return `int`:
  `0` = success, negative = error code.
- Functions that produce output count it in `int` (the `printf` convention).
- Predicates (`is_…`, `has_…`) return `bool`.
- Empty parameter lists are written `(void)`.
- Anything not used outside its file is `static`.
- Keep functions short; one job each.

## 4. Variadic functions

- `va_arg` reads the **promoted** type the caller actually passed:
  `int` for `%d`/`%c`, `unsigned int` for `%u`/`%x`, `char *` for `%s`.
- Never `va_arg(args, int32_t)` / `uint32_t`: on arm-none-eabi these are
  `long` / `unsigned long`, not `int` / `unsigned int`.
- Callers cast fixed-width values to match the specifier:
  `kprintf("%u", (unsigned int)millis());`

## 5. Hardware access

- Bit positions and masks are named in the peripheral header
  (`USART_SR_TXE`, `USART_CR1_UE`), not written as `1UL << 7` in drivers.
- Drivers only move bytes / touch registers. Anything that turns data into
  text or other formats lives outside `drivers/` (e.g. `lib/kprintf.c`).
- Registers accessed through `volatile` peripheral structs only.

## 6. Layout and naming

- `drivers/<periph>.c` / `drivers/<periph>.h` — register-level drivers. Public
  functions prefixed with the module name: `usart_`, `gpio_`, `rcc_`,
  `systick_`.
- `lib/` — hardware-independent code (`kprintf`, string helpers, lists).
- `include/` — headers, with include guards (`#ifndef FOO_H`).
- `board.c` — board bring-up: clocks, pins, USART2, SysTick, and kprintf's
  output.
- `apps/<name>/main.c` — one application per directory; calls `board_init()`
  and uses the modules.
- Each file includes what it uses; no relying on another header's includes.
- Comments use `/* … */`.

## 7. Formatting

- Formatting follows the Linux kernel `.clang-format` (copied from the kernel
  source root): tabs, 8-wide indent, 80 columns, function braces on their own
  line.
- Run `clang-format -i` on every changed `.c`/`.h` file before committing.
- Formatting-only changes go in their own commit, never mixed with code changes.
- Before committing, build every app:

  ```sh
  make clean && for app in blinky console kprintf_test; do make APP=$app || break; done
  ```

## 8. Compiler flags

```make
CFLAGS += -std=gnu11 -Wall -Wextra -Wshadow -Wstrict-prototypes -Werror
```

Run occasionally with `-Wconversion -Wsign-conversion` to catch type mixing,
and fix what it finds rather than adding casts.

## 9. Before each commit

- [ ] Builds with zero warnings.
- [ ] No `typedef` outside peripheral headers.
- [ ] No magic register bits outside peripheral headers.
- [ ] Every cast has a reason.
- [ ] `clang-format` run.
