CC       = arm-none-eabi-gcc
CPUFLAGS = -mcpu=cortex-m4 -mthumb
CFLAGS   = $(CPUFLAGS) -std=gnu11 -g -O0 -ffreestanding -Wall -Wextra -Werror -Iinclude -Idrivers
LDFLAGS  = $(CPUFLAGS) -nostdlib -T linker.ld -Wl,-Map=build/blinky.map

OBJS = build/startup.o build/main.o build/gpio.o build/rcc.o

.PHONY: all clean

all: build/blinky.elf

build/blinky.elf: $(OBJS) linker.ld
	$(CC) $(LDFLAGS) $(OBJS) -o build/blinky.elf

build/startup.o: startup.c include/stm32f446.h | build
	$(CC) $(CFLAGS) -c startup.c -o build/startup.o

build/main.o: apps/blinky/main.c include/stm32f446.h drivers/gpio.h drivers/rcc.h | build
	$(CC) $(CFLAGS) -c apps/blinky/main.c -o build/main.o

build/gpio.o: drivers/gpio.c include/stm32f446.h drivers/gpio.h | build
	$(CC) $(CFLAGS) -c drivers/gpio.c -o build/gpio.o

build/rcc.o: drivers/rcc.c include/stm32f446.h drivers/rcc.h | build
	$(CC) $(CFLAGS) -c drivers/rcc.c -o build/rcc.o

build:
	mkdir -p build

clean:
	rm -rf build
