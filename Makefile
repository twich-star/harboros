# HarborOS build
# Requires an i686-elf cross toolchain (or override CC/AS/LD).

CC      ?= i686-elf-gcc
AS      ?= i686-elf-as
LD      ?= $(CC)

CFLAGS  := -std=gnu11 -ffreestanding -O2 -Wall -Wextra -Iinclude
LDFLAGS := -T linker.ld -ffreestanding -O2 -nostdlib -lgcc

BUILD   := build
KERNEL  := $(BUILD)/harboros.kernel
ISO     := $(BUILD)/harboros.iso

BOOT_OBJ := $(BUILD)/boot.o
KOBJS    := $(BUILD)/main.o $(BUILD)/console.o
OBJS     := $(BOOT_OBJ) $(KOBJS)

.PHONY: all clean run iso dirs

all: dirs $(KERNEL)

dirs:
	@mkdir -p $(BUILD)

$(KERNEL): $(OBJS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

$(BUILD)/boot.o: boot/boot.S
	$(AS) $< -o $@

$(BUILD)/main.o: kernel/main.c include/kernel/console.h
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/console.o: kernel/console.c include/kernel/console.h include/kernel/types.h
	$(CC) $(CFLAGS) -c $< -o $@

iso: all
	@mkdir -p $(BUILD)/isodir/boot/grub
	cp $(KERNEL) $(BUILD)/isodir/boot/harboros.kernel
	cp docs/grub.cfg $(BUILD)/isodir/boot/grub/grub.cfg
	grub-mkrescue -o $(ISO) $(BUILD)/isodir

run: all
	qemu-system-i386 -kernel $(KERNEL)

clean:
	rm -rf $(BUILD)
