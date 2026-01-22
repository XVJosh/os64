# SPDX-License-Identifier: GPL-2.0-only
# Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

# ==========================================================
#  Load Global Configuration
# ==========================================================
CONFIG_FILE := env/config.mk
ifeq ($(wildcard $(CONFIG_FILE)),)
$(error Missing $(CONFIG_FILE)! Run `make -C env all` first.)
endif

include $(CONFIG_FILE)

# ==========================================================
#  Directory Structure
# ==========================================================
DIR_SRC := src
DIR_SRC_UEFI := $(DIR_SRC)/boot/uefi
DIR_SRC_KERNEL := $(DIR_SRC)/kernel

DIR_INC := inc
DIR_INC_COMMON := $(DIR_INC)/common
DIR_INC_UEFI := $(DIR_INC)/boot/uefi
DIR_INC_KERNEL := $(DIR_INC)/kernel

DIR_BUILD := build
DIR_BOOT := $(DIR_BUILD)/boot
DIR_UEFI_OUT := $(DIR_BUILD)/uefi
DIR_KERNEL_OUT := $(DIR_BUILD)/kernel

# ==========================================================
#  GNU-EFI Paths
# ==========================================================
GNU-EFI_INC := $(GNU-EFI)/inc
GNU-EFI_64 := $(GNU-EFI)/x86_64

# build components
GNU-EFI_LDSCRIPT := $(GNU-EFI)/gnuefi/elf_x86_64_efi.lds
GNU-EFI_CRT0 := $(GNU-EFI_64)/gnuefi/crt0-efi-x86_64.o

# ==========================================================
#  Output Targets
# ==========================================================
UEFI_IMG := $(DIR_BOOT)/uefi.img
OVMF_VARS_COPY := $(DIR_BOOT)/OVMF_VARS.fd

rwildcard = $(foreach d,$(wildcard $1*), $(call rwildcard,$d/,$2) $(filter $(subst *,%,$2),$d))

# UEFI sources, objects, intermediate .so, final .EFI
UEFI_SRCS := $(call rwildcard,$(DIR_SRC_UEFI),*.c)
UEFI_OBJS := $(patsubst $(DIR_SRC_UEFI)/%, $(DIR_UEFI_OUT)/%, $(UEFI_SRCS:.c=.o))
UEFI_DEPS := $(UEFI_OBJS:.o=.d)
UEFI_SO := $(DIR_UEFI_OUT)/BOOTX64.so
UEFI_TARGET := $(DIR_UEFI_OUT)/BOOTX64.EFI

# Kernel sources, objects, deps
KERNEL_SRCS := $(call rwildcard,$(DIR_SRC_KERNEL),*.c)
KERNEL_ASM_SRCS := $(call rwildcard,$(DIR_SRC_KERNEL),*.S)
KERNEL_OBJS := $(patsubst $(DIR_SRC_KERNEL)/%, $(DIR_KERNEL_OUT)/%, $(KERNEL_SRCS:.c=.o) $(KERNEL_ASM_SRCS:.S=.o))
KERNEL_DEPS := $(KERNEL_OBJS:.o=.d)
KERNEL_LINKER := $(DIR_SRC_KERNEL)/link.ld
KERNEL_TARGET := $(DIR_KERNEL_OUT)/kernel.elf

# ==========================================================
#  Build Flags
# ==========================================================
CFLAGS_COMMON := -I$(DIR_INC_COMMON) -MP -MMD

# https://wiki.osdev.org/GNU-EFI#Compilation
CFLAGS_UEFI := \
	-fpic \
	-ffreestanding \
	-fno-stack-protector \
	-fno-stack-check \
	-mno-red-zone \
	-fshort-wchar \
	-I$(GNU-EFI_INC) \
	-I$(GNU-EFI_INC)/x86_64 \
	-I$(GNU-EFI_INC)/protocol \
	-I$(DIR_INC_UEFI) \
	$(CFLAGS_COMMON)

# https://wiki.osdev.org/GNU-EFI#Linking
LDFLAGS_UEFI := \
	-shared \
	-Bsymbolic \
	-L$(GNU-EFI_64)/lib \
	-L$(GNU-EFI_64)/gnuefi \
	-T$(GNU-EFI_LDSCRIPT)

# https://wiki.osdev.org/GNU-EFI#Converting_Shared_Object_to_EFI_executable
OBJCOPYFLAGS_UEFI := \
	-j .text \
	-j .sdata \
	-j .data \
	-j .rodata \
	-j .dynamic \
	-j .dynsym \
	-j .rel \
	-j .rela \
	-j .rel.* \
	-j .rela.* \
	-j .reloc \
	--target=efi-app-x86_64 \
	--subsystem=10

CFLAGS_KERNEL := \
	-ffreestanding \
	-nostdlib \
	-mno-red-zone \
	-fno-pie \
	-O2 \
	-Wall \
	-Wextra \
	-I$(DIR_INC_KERNEL) \
	$(CFLAGS_COMMON)

LDFLAGS_KERNEL := \
	-nostdlib \
	-z max-page-size=0x1000 \
	-T$(KERNEL_LINKER)

# ==========================================================
#  Toolchain Configuration
# ==========================================================
CC_UEFI := gcc
LD_UEFI := ld
OBJCOPY_UEFI := objcopy

CROSS_KERNEL := $(TOOLCHAIN)/bin/x86_64-elf-
CC_KERNEL := $(CROSS_KERNEL)gcc
LD_KERNEL := $(CROSS_KERNEL)ld

# ==========================================================
#  Makefile Configuration
# ==========================================================
.PHONY: all boot kernel run clean rebuild help
.DELETE_ON_ERROR:
.SILENT:

# ==========================================================
#  Makefile Targets
# ==========================================================
all: boot kernel

help:
	@echo "Available targets:"
	@echo "  make all     - Build bootloader and kernel"
	@echo "  make boot    - Build bootloader"
	@echo "  make kernel  - Build kernel"
	@echo "  make run     - Build and run in QEMU"
	@echo "  make clean   - Remove build artifacts"
	@echo "  make rebuild - Clean and rebuild"

# Create output directories
$(DIR_UEFI_OUT) $(DIR_KERNEL_OUT) $(DIR_BOOT):
	@mkdir -p $@

# ==========================================================
#  UEFI Bootloader Build (Official GNU-EFI Method)
# ==========================================================
boot: $(UEFI_TARGET)

$(DIR_UEFI_OUT)/%.o: $(DIR_SRC_UEFI)/%.c
	@echo "[*] Compiling $<..."
	@mkdir -p $(dir $@)
	$(CC_UEFI) $(CFLAGS_UEFI) -c $< -o $@

$(UEFI_SO): $(UEFI_OBJS) | $(DIR_UEFI_OUT)
	@echo "[*] Linking $@..."
	$(LD_UEFI) $(LDFLAGS_UEFI) $(GNU-EFI_CRT0) $(UEFI_OBJS) -o $@ -lgnuefi -lefi

$(UEFI_TARGET): $(UEFI_SO)
	@echo "[*] Converting to PE32+ EFI binary..."
	$(OBJCOPY_UEFI) $(OBJCOPYFLAGS_UEFI) $< $@
	@echo "[+] Built: $@"
	@echo ""

# Include header dependencies
-include $(UEFI_DEPS)

# ==========================================================
#  Kernel Build
# ==========================================================
kernel: $(KERNEL_TARGET)

$(DIR_KERNEL_OUT)/%.o: $(DIR_SRC_KERNEL)/%.c
	@echo "[*] Compiling $<..."
	@mkdir -p $(dir $@)
	$(CC_KERNEL) $(CFLAGS_KERNEL) -c $< -o $@

$(DIR_KERNEL_OUT)/%.o: $(DIR_SRC_KERNEL)/%.S
	@echo "[*] Assembling $<..."
	@mkdir -p $(dir $@)
	$(CC_KERNEL) $(CFLAGS_KERNEL) -c $< -o $@

$(KERNEL_TARGET): $(KERNEL_OBJS) $(KERNEL_LINKER) | $(DIR_KERNEL_OUT)
	@echo "[*] Linking $@..."
	$(LD_KERNEL) $(LDFLAGS_KERNEL) -o $@ $(KERNEL_OBJS)
	@echo "[+] Built: $@"
	@echo ""

# Include header dependencies
-include $(KERNEL_DEPS)

# ==========================================================
#  Disk Image & QEMU
# ==========================================================
$(UEFI_IMG): $(UEFI_TARGET) $(KERNEL_TARGET) | $(DIR_BOOT)
	@echo "[*] Creating writable OVMF_VARS copy..."
	cp $(OVMF_VARS) $(OVMF_VARS_COPY)
	@echo "[*] Creating FAT disk image..."
	rm -f $@
	dd if=/dev/zero of=$@ bs=1M count=64 status=none
	mformat -i $@ ::
	mmd -i $@ ::/EFI
	mmd -i $@ ::/EFI/BOOT
	mcopy -i $@ $(UEFI_TARGET) ::/EFI/BOOT/BOOTX64.EFI
	mcopy -i $@ $(KERNEL_TARGET) ::/EFI/BOOT/kernel.elf
	@echo "[+] Disk image created: $@"

run: $(UEFI_IMG)
	@echo "[*] Launching QEMU..."
	qemu-system-x86_64 \
	-enable-kvm \
	-m 256M \
	-drive if=pflash,format=raw,readonly=on,file=$(OVMF_CODE) \
	-drive if=pflash,format=raw,file=$(OVMF_VARS_COPY) \
	-drive format=raw,file=$(UEFI_IMG) \
	-vga std \
	-serial stdio

clean:
	@echo "[*] Cleaning build artifacts..."
	rm -rf $(DIR_BUILD)

rebuild: clean all
