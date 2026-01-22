# SPDX-License-Identifier: GPL-2.0-only
# Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

export LC_ALL=C
export LANG=C

# ==========================================================
#  Host Operating System
# ==========================================================
DISTRO := $(shell . /etc/os-release 2>/dev/null && echo $$ID)

# ==========================================================
#  Directories
# ==========================================================
DIR_ROOT := $(CURDIR)
DIR_BUILD := $(DIR_ROOT)/build
DIR_TOOLCHAIN := $(DIR_ROOT)/toolchain
DIR_FIRMWARE := $(DIR_ROOT)/firmware
DIR_LIBRARIES := $(DIR_ROOT)/lib
FILE_CONFIG := $(DIR_ROOT)/config.mk

# ==========================================================
#  Build Configuration Flags
# ==========================================================
MAKEFLAGS += --no-print-directory
MAKE_JOBS ?= $(shell nproc)

V ?= 0
ifeq ($(V),1)
    Q :=
    QGIT :=
    REDIRECT :=
else
    Q := @
    QGIT := --quiet
    REDIRECT := >/dev/null 2>&1
endif

# ==========================================================
#  Toolchain Targets
# ==========================================================
ARCH := x86_64
TARGET := $(ARCH)-elf

VER_BINUTILS ?= 2.44
VER_GCC ?= 15.2.0

# ==========================================================
#  Toolchain Configuration Flags
# ==========================================================
CONFIGURE_ENV := CFLAGS="-O2 -pipe" CXXFLAGS="-O2 -pipe"

BINUTILS_FLAGS := \
	--with-sysroot \
	--disable-nls \
	--disable-werror \
	--disable-multilib \
	--disable-gdb \
	--disable-gprofng \
	--disable-plugins \
	--enable-gold=no \
	--disable-shared

GCC_FLAGS := \
	--enable-languages=c,c++ \
	--disable-nls \
	--disable-multilib \
	--disable-libgomp \
	--disable-libquadmath \
	--disable-libvtv \
	--disable-libstdcxx-pch \
	--with-newlib \
	--without-headers \
	--disable-hosted-libstdcxx \
	--disable-libssp \
	--disable-libsanitizer

# ==========================================================
#  Firmware Configuration
# ==========================================================
OVMF_PATH := $(shell \
	if [ -d "/usr/share/OVMF" ]; then \
		echo "/usr/share/OVMF"; \
	elif [ -d "/usr/share/edk2/ovmf" ]; then \
		echo "/usr/share/edk2/ovmf"; \
	fi)

OVMF_CODE := $(shell \
	if [ -n "$(OVMF_PATH)" ] && [ -f "$(OVMF_PATH)/OVMF_CODE.fd" ]; then \
		echo "OVMF_CODE.fd"; \
	elif [ -n "$(OVMF_PATH)" ] && [ -f "$(OVMF_PATH)/OVMF_CODE_4M.fd" ]; then \
		echo "OVMF_CODE_4M.fd"; \
	fi)

OVMF_VARS := $(shell \
	if [ -n "$(OVMF_PATH)" ] && [ -f "$(OVMF_PATH)/OVMF_VARS.fd" ]; then \
		echo "OVMF_VARS.fd"; \
	elif [ -n "$(OVMF_PATH)" ] && [ -f "$(OVMF_PATH)/OVMF_VARS_4M.fd" ]; then \
		echo "OVMF_VARS_4M.fd"; \
	fi)

# ==========================================================
#  Makefile Configuration
# ==========================================================
.PHONY: all packages sources toolchain firmware libraries config clean clean-all help
.NOTPARALLEL: all toolchain firmware libraries config

# ==========================================================
#  Makefile Targets
# ==========================================================
all: toolchain firmware libraries config

help:
	@echo "Available targets:"
	@echo "  $(MAKE) packages  - Install required system packages"
	@echo "  $(MAKE) all       - Build toolchain, firmware, and libraries"
	@echo "  $(MAKE) sources   - Download toolchain sources"
	@echo "  $(MAKE) toolchain - Build x86_64-elf cross-compiler"
	@echo "  $(MAKE) firmware  - Copy OVMF firmware files"
	@echo "  $(MAKE) libraries - Clone and build GNU-EFI"
	@echo "  $(MAKE) config    - Generate config.mk"
	@echo "  $(MAKE) clean     - Remove build artifacts"
	@echo "  $(MAKE) clean-all - Full cleanup (removes toolchain)"

packages: $(DIR_ROOT)/stage_packages_done
$(DIR_ROOT)/stage_packages_done:
	@echo "Detected Host OS: $(DISTRO)"
	@echo "[*] Installing required packages..."
ifeq ($(DISTRO),fedora)
	$(Q)sudo dnf install -y \
		tar wget git \
		make gcc gcc-c++ \
		bison flex texinfo \
		gmp-devel libmpc-devel mpfr-devel isl-devel \
		qemu edk2-ovmf mtools
#	Supported but not tested!
else ifeq ($(DISTRO),ubuntu)
	$(Q)sudo apt install -y \
		tar wget git \
		build-essential \
		bison flex texinfo \
		libgmp3-dev libmpc-dev libmpfr-dev libisl-dev \
		qemu-system ovmf mtools
#	Supported but not tested!
else ifeq ($(DISTRO),arch)
	$(Q)sudo pacman -Syu --needed \
		tar wget git \
		base-devel \
		bison flex texinfo \
		gmp libmpc mpfr \
		qemu edk2-ovmf mtools
else
	@echo "[-] ERROR: Unsupported distribution: $(DISTRO)"
	@echo ""
	@echo "Please manually install the following:"
	@echo "  Build Tools:     tar, wget, git, make, gcc, g++"
	@echo "  Build Utilities: bison, flex, texinfo"
	@echo "  Libraries:       GMP, MPC, MPFR, ISL (with development headers)"
	@echo "  Virtualization:  QEMU, OVMF firmware"
	@exit 1
endif
	@echo "[+] Required packages installed."
	@touch $@

sources: $(DIR_ROOT)/stage_sources_done
$(DIR_ROOT)/stage_sources_done:
	@echo "[*] Downloading toolchain sources..."
	@mkdir -p $(DIR_BUILD)/sources
	$(Q)wget -c -P $(DIR_BUILD)/sources https://ftp.gnu.org/gnu/binutils/binutils-$(VER_BINUTILS).tar.xz $(REDIRECT)
	$(Q)wget -c -P $(DIR_BUILD)/sources https://ftp.gnu.org/gnu/gcc/gcc-$(VER_GCC)/gcc-$(VER_GCC).tar.xz $(REDIRECT)
	$(Q)[ -d "$(DIR_BUILD)/sources/binutils-$(VER_BINUTILS)" ] || tar -xf $(DIR_BUILD)/sources/binutils-$(VER_BINUTILS).tar.xz -C $(DIR_BUILD)/sources $(REDIRECT)
	$(Q)[ -d "$(DIR_BUILD)/sources/gcc-$(VER_GCC)" ] || tar -xf $(DIR_BUILD)/sources/gcc-$(VER_GCC).tar.xz -C $(DIR_BUILD)/sources $(REDIRECT)
	@echo "[+] Toolchain sources downloaded.\n"
	@touch $@

toolchain: $(DIR_ROOT)/stage_toolchain_done
$(DIR_ROOT)/stage_toolchain_done: sources
	@echo "[*] Building bare-metal toolchain ($(TARGET))... [WARNING: This may take a while]"
	@mkdir -p $(DIR_BUILD) $(DIR_TOOLCHAIN)/$(TARGET)
#	Build Binutils
	$(Q)set -e; \
	mkdir -p $(DIR_BUILD)/binutils; \
	cd $(DIR_BUILD)/binutils \
	&& $(CONFIGURE_ENV) \
		$(DIR_BUILD)/sources/binutils-$(VER_BINUTILS)/configure \
		--target=$(TARGET) \
		--prefix=$(DIR_TOOLCHAIN)/$(TARGET) \
		$(BINUTILS_FLAGS) \
		$(REDIRECT) \
	&& echo "[*] Making Binutils..." \
	&& $(MAKE) -j$(MAKE_JOBS) $(REDIRECT) \
	&& echo "[*] Installing Binutils..." \
	&& $(MAKE) install $(REDIRECT)
#	Build GCC
	$(Q)set -e; \
	mkdir -p $(DIR_BUILD)/gcc; \
	cd $(DIR_BUILD)/gcc \
	&& $(CONFIGURE_ENV) \
		$(DIR_BUILD)/sources/gcc-$(VER_GCC)/configure \
		--target=$(TARGET) \
		--prefix=$(DIR_TOOLCHAIN)/$(TARGET) \
		$(GCC_FLAGS) \
		$(REDIRECT) \
	&& echo "[*] Making GCC..." \
	&& $(MAKE) all-gcc -j$(MAKE_JOBS) $(REDIRECT) \
	&& echo "[*] Installing GCC..." \
	&& $(MAKE) all-target-libgcc -j$(MAKE_JOBS) $(REDIRECT) \
	&& echo "[*] Making GCC libgcc..." \
	&& $(MAKE) install-gcc $(REDIRECT) \
	&& echo "[*] Installing GCC libgcc..." \
	&& $(MAKE) install-target-libgcc $(REDIRECT)
#	Verify toolchain was built successfully
	@if [ ! -f "$(DIR_TOOLCHAIN)/$(TARGET)/bin/$(TARGET)-gcc" ]; then \
		echo "[-] ERROR: Toolchain build failed - gcc not found"; \
		exit 1; \
	fi
	@if [ ! -f "$(DIR_TOOLCHAIN)/$(TARGET)/bin/$(TARGET)-ld" ]; then \
		echo "[-] ERROR: Toolchain build failed - ld not found"; \
		exit 1; \
	fi
	@echo "[+] Toolchain built successfully."
	@touch $@

firmware: $(DIR_ROOT)/stage_firmware_done
$(DIR_ROOT)/stage_firmware_done:
	@echo "[*] Installing OVMF firmware..."
	@if [ -z "$(OVMF_PATH)" ]; then \
		echo "[-] ERROR: Could not locate any OVMF directory"; \
		echo "[-] Run 'make packages' first to install OVMF"; \
		exit 1; \
	fi
	@if [ -z "$(OVMF_CODE)" ]; then \
		echo "[-] ERROR: No OVMF files found in $(OVMF_PATH)"; \
		exit 1; \
	fi
	@mkdir -p $(DIR_FIRMWARE)
	@cp $(OVMF_PATH)/$(OVMF_CODE) $(DIR_FIRMWARE)/$(OVMF_CODE)
	@cp $(OVMF_PATH)/$(OVMF_VARS) $(DIR_FIRMWARE)/$(OVMF_VARS)
	@echo "[+] OVMF firmware installed."
	@touch $@

libraries: $(DIR_ROOT)/stage_libraries_done
$(DIR_ROOT)/stage_libraries_done:
	@echo "[*] Cloning gnu-efi..."
	@mkdir -p $(DIR_LIBRARIES)
	@if [ ! -d "$(DIR_LIBRARIES)/gnu-efi" ]; then \
		git clone $(QGIT) https://git.code.sf.net/p/gnu-efi/code $(DIR_LIBRARIES)/gnu-efi; \
	else \
		echo "[*] gnu-efi already exists, skipping clone."; \
	fi
	@echo "[*] Building gnu-efi..."
	$(Q)$(MAKE) -C $(DIR_LIBRARIES)/gnu-efi $(REDIRECT)
	@echo "[+] gnu-efi built successfully."
	@touch $@

config: $(DIR_ROOT)/stage_config_done
$(DIR_ROOT)/stage_config_done: $(DIR_ROOT)/stage_toolchain_done $(DIR_ROOT)/stage_firmware_done $(DIR_ROOT)/stage_libraries_done
	@echo "[*] Generating configuration file ($(FILE_CONFIG))..."
	@echo "ARCH := $(ARCH)" > $(FILE_CONFIG)
	@echo "TOOLCHAIN := $(DIR_TOOLCHAIN)/$(TARGET)" >> $(FILE_CONFIG)
	@echo "OVMF_CODE := $(DIR_FIRMWARE)/$(OVMF_CODE)" >> $(FILE_CONFIG)
	@echo "OVMF_VARS := $(DIR_FIRMWARE)/$(OVMF_VARS)" >> $(FILE_CONFIG)
	@echo "GNU-EFI := $(DIR_LIBRARIES)/gnu-efi" >> $(FILE_CONFIG)
	@echo "" >> $(FILE_CONFIG)
	@echo "[*] Configuration written to $(FILE_CONFIG)"
	@echo "[+] Configuration file generated."
	@touch $@

clean:
	@echo "[*] Cleaning build..."
	@rm -rf $(DIR_BUILD)

clean-all:
	@echo "[*] Performing full cleanup..."
	@rm -rf $(DIR_BUILD) $(DIR_TOOLCHAIN) $(DIR_FIRMWARE) $(DIR_LIBRARIES) $(FILE_CONFIG) $(DIR_ROOT)/*_done
