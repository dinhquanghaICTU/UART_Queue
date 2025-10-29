# Project name
PROJECT := main

# Kiến trúc
MCU := cortex-m3

# Linker và startup file
LD_SCRIPT    := stm32f103c8.ld
STARTUP_FILE := startup_stm32f103c8.c

# Toolchains
GCC := /usr/bin/arm-none-eabi-gcc
CP  := /usr/bin/arm-none-eabi-objcopy
ASM := /usr/bin/arm-none-eabi-as

# Thư mục
SRC_DIR     := src
INC_DIR     := inc 
BUILD_DIR   := build
STARTUP_DIR := startup
LINKER_DIR  := linker

# Source & Object files
SRC_FILES := $(wildcard $(SRC_DIR)/*.c) $(STARTUP_DIR)/$(STARTUP_FILE)
OBJECTS   := $(SRC_FILES:%.c=$(BUILD_DIR)/%.o)

# Flags
CFLAGS  := -mcpu=$(MCU) -mthumb -Wall -O2 -ffreestanding -nostdlib -I$(INC_DIR)
LDFLAGS := -T$(LINKER_DIR)/$(LD_SCRIPT) -nostdlib

# Targets
all: main

main: $(BUILD_DIR)/$(PROJECT).elf
bin: $(BUILD_DIR)/$(PROJECT).bin
hex: $(BUILD_DIR)/$(PROJECT).hex

# Build ELF
$(BUILD_DIR)/$(PROJECT).elf: $(OBJECTS)
	@mkdir -p $(BUILD_DIR)
	$(GCC) $(CFLAGS) $^ $(LDFLAGS) -o $@

# Compile .c -> .o
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(GCC) $(CFLAGS) -c $< -o $@

# ELF -> BIN
$(BUILD_DIR)/$(PROJECT).bin: $(BUILD_DIR)/$(PROJECT).elf
	$(CP) -O binary $< $@

# ELF -> HEX
$(BUILD_DIR)/$(PROJECT).hex: $(BUILD_DIR)/$(PROJECT).elf
	$(CP) -O ihex $< $@

# Clean build
clean:
	@rm -rf $(BUILD_DIR)

# Flash
flash: $(BUILD_DIR)/$(PROJECT).bin
	st-flash write $(BUILD_DIR)/$(PROJECT).bin 0x8000000
