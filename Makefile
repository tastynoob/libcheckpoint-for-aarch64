CROSS_COMPILE ?= aarch64-none-linux-gnu-
CC := $(CROSS_COMPILE)gcc
LD := $(CROSS_COMPILE)ld
OBJCOPY := $(CROSS_COMPILE)objcopy

O ?= build
BINARY ?= $(O)/gcpt.bin
ELF ?= $(O)/gcpt.elf
LINK_ADDRESS ?= 0x40000000
PAYLOAD_POSITION ?= 0x40100000

SRC_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
OBJ := $(O)/boot.o

ifeq ($(strip $(PAYLOAD)),)
$(error PAYLOAD is required)
endif

.PHONY: all clean

all: $(BINARY)

$(O):
	mkdir -p $@

$(OBJ): $(SRC_DIR)/src/boot.S | $(O)
	$(CC) -x assembler-with-cpp -ffreestanding -nostdlib \
		-DPAYLOAD_PATH=\"$(abspath $(PAYLOAD))\" \
		-c -o $@ $<

$(ELF): $(OBJ) $(SRC_DIR)/src/linker.ld
	$(LD) -T $(SRC_DIR)/src/linker.ld \
		--defsym=LINK_ADDRESS=$(LINK_ADDRESS) \
		--defsym=PAYLOAD_POSITION=$(PAYLOAD_POSITION) \
		-o $@ $(OBJ)

$(BINARY): $(ELF)
	mkdir -p $(dir $@)
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf $(O)
