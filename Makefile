CC       = arm-none-eabi-gcc
CPUFLAGS = -mcpu=cortex-m4 -mthumb
CFLAGS = $(CPUFLAGS) -std=gnu11 -g -O0 -ffreestanding -Wall -Wextra -Wshadow -Wstrict-prototypes -Werror \
         -Iinclude -Idrivers -MMD -MP
APP     ?= blinky
BUILD    = build/$(APP)
LDFLAGS  = $(CPUFLAGS) -nostdlib -T linker.ld -Wl,-Map=$(BUILD)/$(APP).map

SRCS = startup.c board.c $(wildcard drivers/*.c) $(wildcard lib/*.c) apps/$(APP)/main.c
OBJS = $(patsubst %.c,$(BUILD)/%.o,$(SRCS))
DEPS = $(OBJS:.o=.d)

.PHONY: all clean flash

all: $(BUILD)/$(APP).elf
$(BUILD)/$(APP).elf: $(OBJS) linker.ld
	$(CC) $(LDFLAGS) $(OBJS) -o $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

flash: $(BUILD)/$(APP).elf
	openocd -f board/st_nucleo_f4.cfg -c "program $(abspath $<) verify reset exit"

clean:
	rm -rf build

-include $(DEPS)
