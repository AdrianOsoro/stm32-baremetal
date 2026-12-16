# stm32-baremetal

Bare-metal C firmware for the STM32F446RE (NUCLEO-F446RE board), written from
the reset vector up: my own linker script, startup code, register-level
drivers and `printf`-style output. No HAL, no CMSIS, no libopencm3, no C
library (`-nostdlib`).

The goal is to understand exactly what the hardware is doing, and to build
towards a small OS of my own on this board.

## What works

- **Startup:** vector table, `.data` copy from flash to SRAM, `.bss` zeroing,
  then `main()` (`startup.c`, `linker.ld`).
- **GPIO:** pin modes and alternate functions; on-board LED (PA5).
- **SysTick:** 1 ms tick, `millis()`, `delay_ms()`, wrap-safe
  `delay_until()` for drift-free periodic loops, optional tick callback.
- **USART2:** 115200 baud TX from the 16 MHz HSI, to the ST-LINK virtual COM
  port.
- **kprintf:** `%d %u %x %s %c %p %%`, output through a function pointer so
  the formatting code knows nothing about the UART.
- **On-target tests:** `kprintf_test` checks number and format edge cases
  (0, `INT_MIN`, `0xFFFFFFFF`, base 2, invalid bases, `NULL` strings, a
  trailing `%`, return values).

## Hardware and tools

- NUCLEO-F446RE (Cortex-M4F, 512 KB flash, 128 KB SRAM)
- `arm-none-eabi-gcc` 15.2
- OpenOCD (ST-LINK), GDB
- A serial terminal, e.g. `tio`
- Developed on Fedora Linux

## Layout

```text
startup.c, linker.ld    reset handler, vector table, memory map
board.c                 board bring-up: clocks, pins, USART2, SysTick,
                        kprintf output
include/stm32f446.h     register-overlay structs and base addresses
drivers/                register-level drivers: rcc, gpio, systick, usart
lib/kprintf.c           hardware-independent formatted output
apps/<name>/main.c      one application per directory
```

## Applications

| App | What it does |
| --- | --- |
| `blinky` | Blinks the LED with a busy-wait loop; the first bring-up test. |
| `console` | Prints a kprintf sample, then a 1 Hz `ms=` heartbeat with the LED. |
| `kprintf_test` | Prints `want X  got Y` for every kprintf/number test case. |

## Build, flash, debug

```sh
make APP=console                # build build/console/console.elf
make APP=console flash          # program over ST-LINK with OpenOCD
tio -b 115200 /dev/ttyACM0      # serial console
```

Debugging with GDB:

```sh
openocd -f board/st_nucleo_f4.cfg               # terminal 1
arm-none-eabi-gdb build/console/console.elf     # terminal 2
(gdb) target extended-remote :3333
(gdb) monitor reset halt
(gdb) load
```

Build every app (run before each commit):

```sh
make clean && for app in blinky console kprintf_test; do make APP=$app || break; done
```

## Sample output

`kprintf_test` on the board (trimmed):

```text
--- kprintf_test start ---
want 0  got 0
want 4294967295  got 4294967295
want 0xDEADBEEF  got 0xDEADBEEF
want 11111111111111111111111111111111  got 11111111111111111111111111111111
want   got
want 0x10007 or 0x7  got 0x10007
want -2147483648  got -2147483648
want NULL  got NULL
want 50%  got 50%
want [abc] n=5  got [abc] n=5
--- kprintf_test end ---
```

## Code standard

The code follows a written standard based on the Linux kernel coding style,
adapted for bare metal: see [CODING_STYLE.md](CODING_STYLE.md). Formatting
uses the kernel's `.clang-format`, and the build uses
`-Wall -Wextra -Wshadow -Wstrict-prototypes -Werror`.

## Next

- USART2 RX and a small command console
- Interrupt-driven UART
- Context switching and a simple scheduler, towards a mini OS
