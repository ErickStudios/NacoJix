
ARCH ?= x86

CC = gcc
AS = gcc
CFLAGS =
LDFLAGS =
QEMU =
BUILD = build/$(ARCH)
GNFILE = $(ARCH).c

ifeq ($(ARCH),x86)

    CC = gcc
    AS = gcc

    CFLAGS = -m32 \
             -ffreestanding \
             -fno-pie \
             -fno-stack-protector \
             -O2 \
             -Wall \
             -Wextra

    LDFLAGS = -m32 \
              -nostdlib \
              -no-pie \
              -T boot/x86/linker.ld \
              -Wl,--build-id=none

    QEMU = qemu-system-i386
    BOOT_MODE = grub
    GRUB_MKRESCUE = grub-mkrescue
    ISO_DIR = $(BUILD)/iso
    ISO = $(BUILD)/jix.iso

else ifeq ($(ARCH),riscv64)

    CC = riscv64-unknown-elf-gcc
    AS = riscv64-unknown-elf-gcc

    CFLAGS = -march=rv64gc \
             -mabi=lp64d \
             -mcmodel=medany \
             -ffreestanding \
             -fno-builtin \
             -fno-stack-protector \
             -O2 \
             -Wall \
             -Wextra

    LDFLAGS = -march=rv64gc \
              -mabi=lp64d \
              -mcmodel=medany \
              -nostdlib \
              -nostartfiles \
              -T boot/riscv64/linker.ld \
              -Wl,--build-id=none

    QEMU = qemu-system-riscv64
    BOOT_MODE = direct

else ifeq ($(ARCH),riscv32)

    CC = riscv64-unknown-elf-gcc
    AS = riscv64-unknown-elf-gcc

    CFLAGS = -march=rv32imac \
             -mabi=ilp32 \
             -ffreestanding \
             -fno-builtin \
             -fno-stack-protector \
             -O2 \
             -Wall \
             -Wextra

    LDFLAGS = -march=rv32imac \
              -mabi=ilp32 \
              -nostdlib \
              -nostartfiles \
              -T boot/riscv32/linker.ld \
              -Wl,--build-id=none

    QEMU = qemu-system-riscv32
    BOOT_MODE = direct

else
    $(error Arquitectura no soportada: $(ARCH))
endif

OBJECTS = \
    $(BUILD)/boot.o \
    $(BUILD)/main.o \
    $(BUILD)/memheap.o \
    $(BUILD)/jix.o \
    $(BUILD)/tty.o \
    $(BUILD)/conout.o

all: $(BUILD)/jix.elf

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/boot.o: boot/$(ARCH)/boot.S | $(BUILD)
	$(AS) $(CFLAGS) -c $< -o $@

$(BUILD)/tty.o: kernel/tty/$(GNFILE) | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/conout.o: kernel/conout/$(GNFILE) | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/main.o: kernel/main.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/memheap.o: kernel/memory/heap.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/jix.o: kernel/jix.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/jix.elf: $(OBJECTS)
	$(CC) $(LDFLAGS) $^ -lgcc -o $@

$(ISO): $(BUILD)/jix.elf
	mkdir -p $(ISO_DIR)/boot/grub
	cp $< $(ISO_DIR)/boot/jix.elf
	cp boot/x86/grub.cfg $(ISO_DIR)/boot/grub/grub.cfg
	$(GRUB_MKRESCUE) -o $@ $(ISO_DIR)

ifeq ($(ARCH),x86)
all: $(ISO)
else
all: $(BUILD)/jix.elf
endif

run: all
ifeq ($(ARCH),x86)
	qemu-system-i386 -machine pc -m 128M \
	    -cdrom $(BUILD)/jix.iso -boot d
else ifeq ($(ARCH),riscv64)
	qemu-system-riscv64 -machine virt -cpu rv64 \
	    -m 128M -nographic -bios default \
	    -kernel $(BUILD)/jix.elf
else ifeq ($(ARCH),riscv32)
	qemu-system-riscv32 -machine virt \
	    -m 128M -nographic -bios opensbi/build32/platform/generic/firmware/fw_dynamic.bin \
	    -kernel $(BUILD)/jix.elf
endif

clean:
	rm -rf $(BUILD)

.PHONY: all run clean
