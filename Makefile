# mini-ecu-network - bare-metal STM32H753 build
# Usage:  make            -> build/ecu_a.elf
#         make run        -> start Renode with ECU A
#         make clean
CC      := arm-none-eabi-gcc
SIZE    := arm-none-eabi-size

APP     ?= ecu_a
BUILD   := build

CPUFLAGS := -mcpu=cortex-m7 -mthumb -mfloat-abi=soft
CFLAGS   := $(CPUFLAGS) -std=c11 -O0 -g3 -Wall -Wextra -Wno-override-init \
            -ffreestanding -ffunction-sections -fdata-sections -Iinclude -Idrivers
LDFLAGS  := $(CPUFLAGS) -nostdlib -T linker/stm32h753.ld -Wl,--gc-sections \
            -Wl,-Map=$(BUILD)/$(APP).map -lgcc

SRCS := startup/startup_stm32h753.c $(wildcard drivers/*.c) $(wildcard apps/$(APP)/*.c)
OBJS := $(patsubst %.c,$(BUILD)/%.o,$(SRCS))

all: $(BUILD)/$(APP).elf

$(BUILD)/$(APP).elf: $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@
	$(SIZE) $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	renode renode/$(APP).resc

clean:
	rm -rf $(BUILD)

.PHONY: all run clean
