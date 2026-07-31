CROSS_COMPILE ?= aarch64-none-linux-gnu-
CC := $(CROSS_COMPILE)gcc
LD := $(CROSS_COMPILE)ld
OBJCOPY := $(CROSS_COMPILE)objcopy
CFLAGS ?=
CFLAGS += -I$(SRC_DIR)/include
CFLAGS += -ffreestanding -fno-builtin -fno-common -fno-pic -fno-pie
CFLAGS += -mgeneral-regs-only
CFLAGS += -Wall -Wextra -O2
ASFLAGS ?=
ASFLAGS += $(CFLAGS)
ASFLAGS += -march=armv8.2-a+sve

O ?= build
BINARY ?= $(O)/gcpt.bin
ELF ?= $(O)/gcpt.elf
LINK_ADDRESS ?= 0x40000000
PAYLOAD_POSITION ?= 0x40100000
UART_BASE ?= 0x09000000
UART_CLOCK ?= 24000000
UART_BAUD ?= 115200

SRC_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
SRCS_C := src/restorer.c src/uart.c
SRCS_S := src/boot.S src/restore.S
OBJS := $(addprefix $(O)/,$(SRCS_C:.c=.o) $(SRCS_S:.S=.o))

ifeq ($(strip $(PAYLOAD)),)
$(error PAYLOAD is required)
endif

.PHONY: all clean

all: $(BINARY)

$(O):
	mkdir -p $@

$(O)/src:
	mkdir -p $@

$(O)/src/%.o: $(SRC_DIR)/src/%.c | $(O)/src
	$(CC) $(CFLAGS) -DUART_BASE=$(UART_BASE) \
		-DUART_CLOCK=$(UART_CLOCK) -DUART_BAUD=$(UART_BAUD) \
		-c -o $@ $<

$(O)/src/%.o: $(SRC_DIR)/src/%.S | $(O)/src
	$(CC) $(ASFLAGS) -x assembler-with-cpp -nostdlib \
		-DPAYLOAD_PATH=\"$(abspath $(PAYLOAD))\" \
		-c -o $@ $<

$(ELF): $(OBJS) $(SRC_DIR)/src/linker.ld
	$(LD) -T $(SRC_DIR)/src/linker.ld \
		--defsym=LINK_ADDRESS=$(LINK_ADDRESS) \
		--defsym=PAYLOAD_POSITION=$(PAYLOAD_POSITION) \
		-o $@ $(OBJS)

$(BINARY): $(ELF)
	mkdir -p $(dir $@)
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf $(O)
