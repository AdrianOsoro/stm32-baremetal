CC       = arm-none-eabi-gcc
CPUFLAGS = -mcpu=cortex-m4 -mthumb
CFLAGS   = $(CPUFLAGS) -std=gnu11 -g -O0 -ffreestanding -Wall -Wextra -Werror -Iinclude -Idrivers
APP ?= blinky
LDFLAGS  = $(CPUFLAGS) -nostdlib -T linker.ld -Wl,-Map=build/$(APP).map

OBJS = build/startup.o build/$(APP)/main.o build/gpio.o build/rcc.o

.PHONY: all clean

all: build/$(APP).elf

build/$(APP).elf: $(OBJS) linker.ld
	$(CC) $(LDFLAGS) $(OBJS) -o build/$(APP).elf

build/startup.o: startup.c include/stm32f446.h | build
	$(CC) $(CFLAGS) -c startup.c -o build/startup.o

build/$(APP)/main.o: apps/$(APP)/main.c include/stm32f446.h drivers/gpio.h drivers/rcc.h | build
	mkdir -p build/$(APP)
	$(CC) $(CFLAGS) -c apps/$(APP)/main.c -o build/$(APP)/main.o

build/gpio.o: drivers/gpio.c include/stm32f446.h drivers/gpio.h | build
	$(CC) $(CFLAGS) -c drivers/gpio.c -o build/gpio.o

build/rcc.o: drivers/rcc.c include/stm32f446.h drivers/rcc.h | build
	$(CC) $(CFLAGS) -c drivers/rcc.c -o build/rcc.o

build:
	mkdir -p build

clean:
	rm -rf build
