# Makefile
ASM = nasm
CC = gcc
LD = ld
CFLAGS = -m64 -ffreestanding -O2 -Wall -Wextra -fno-stack-protector
LDFLAGS = -T linker.ld

BUILD_DIR = build
SRC_DIR = src
ISO_DIR = iso

KERNEL_ELF = $(BUILD_DIR)/kernel.elf

.PHONY: all clean iso run

all: $(KERNEL_ELF)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(KERNEL_ELF): $(BUILD_DIR) $(SRC_DIR)/boot.S $(SRC_DIR)/kernel.c linker.ld
	${CC} ${CFLAGS} -c $(SRC_DIR)/kernel.c -o $(BUILD_DIR)/kernel.o
	${ASM} -f elf64 $(SRC_DIR)/boot.S -o $(BUILD_DIR)/boot.o
	${LD} $(LDFLAGS) -o $(KERNEL_ELF) $(BUILD_DIR)/boot.o $(BUILD_DIR)/kernel.o

iso: all
	mkdir -p $(ISO_DIR)/boot/grub
	cp $(KERNEL_ELF) $(ISO_DIR)/boot/kernel.elf
	cp iso/boot/grub/grub.cfg $(ISO_DIR)/boot/grub/grub.cfg
	# create iso (requires grub-mkrescue / xorriso)
	grub-mkrescue -o novalinux.iso $(ISO_DIR) 2>/dev/null || xorriso -as mkisofs -o novalinux.iso -isohybrid-mbr /usr/lib/ISOLINUX/isohdpfx.bin -c boot.catalog -b boot/grub/i386-pc/eltorito.img $(ISO_DIR)

run: iso
	qemu-system-x86_64 -cdrom novalinux.iso -m 1024

clean:
	rm -rf $(BUILD_DIR) novalinux.iso $(ISO_DIR)/boot/kernel.elf
