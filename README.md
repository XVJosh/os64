# os 64

A 64-bit x86_64 operating system written largley from scratch in C, featuring a UEFI bootloader and a custom kernel.

## Status

This project is under active development and is not yet a general-purpose operating system.
Features and APIs may change frequently.

## Project Structure

### Bootloader (UEFI)
The bootloader is a UEFI application that:
1. Initializes UEFI boot services
2. Locates and loads `EFI/BOOT/kernel.elf` from the boot partition
3. Parses the ELF64 format and loads kernel segments into memory
4. Builds a memory map of available physical memory
5. Sets up a framebuffer for the kernel's console
6. Exits UEFI boot services
7. Jumps to the kernel entry point

### Kernel
The kernel:
1. Initializes the framebuffer and console
2. Sets up the Global Descriptor Table (GDT)
3. Configures the Interrupt Descriptor Table (IDT)
4. Initializes the APIC for interrupt management
5. Implements a simple console output system

## Build System

### Environment Makefile (`env/Makefile`)
The environment setup Makefile:
- Detects host Linux distribution automatically
- Installs distribution-specific packages
- Downloads specific versions of GCC and Binutils
- Configures and builds a bare-metal cross-compiler
- Manages build stages with checkpoint files (`stage_*_done`)
- Generates `config.mk` with toolchain paths

### Root Makefile (`./Makefile`)
The root `Makefile` orchestrates the entire build:
- Automatically includes `env/config.mk` (fails if not present)
- Compiles UEFI bootloader using GNU-EFI
- Compiles kernel using cross-compiler
- Links both with appropriate flags for bare-metal execution
- Creates bootable FAT32 disk image
- Provides convenient `make run` target for testing

## Requirements

### Supported Linux Distributions
- Fedora (tested)
- Ubuntu (supported but not extensively tested)
- Arch Linux (supported but not extensively tested)

### Build Dependencies
The build environment setup will automatically install these:
- **Build Tools**: `tar`, `wget`, `git`, `make`, `gcc`, `g++`
- **Build Utilities**: `bison`, `flex`, `texinfo`
- **Disk Tools**: `mtools` (for FAT filesystem image creation)
- **Libraries**: GMP, MPC, MPFR, ISL (with development headers)
- **Firmware**: OVMF (UEFI firmware for QEMU)
- **Virtualization**: QEMU (for testing)

## Building

This project uses a two-stage build process:

### 1. Setup Build Environment (First Time Only)

The `env/` directory contains a self-contained build system that:
- Installs system packages (requires sudo)
- Downloads and builds a bare-metal x86_64-elf cross-compiler toolchain (GCC 15.2.0 + Binutils 2.44)
- Copies OVMF UEFI firmware files
- Clones and builds GNU-EFI library
- Generates a configuration file for the main build

```bash
cd env
make packages # Install system packages (run this FIRST)
make all      # Build toolchain, firmware, and libraries
```

**Note**: The toolchain build is a lengthy process. The `env/Makefile` will:
- Download source archives
- Compile Binutils and GCC from source
- Use all available CPU cores (configurable via `MAKE_JOBS`)

Available env targets:
```bash
make packages  # Install required system packages
make sources   # Download toolchain sources
make toolchain # Build x86_64-elf cross-compiler
make firmware  # Copy OVMF firmware files
make libraries # Clone and build GNU-EFI
make config    # Generate config.mk
make clean     # Remove build artifacts
make clean-all # Full cleanup (removes toolchain)
```

### 2. Build the OS

Once the environment is set up, build the bootloader and kernel:

```bash
make all     # Build both bootloader and kernel
make boot    # Build bootloader
make kernel  # Build kernel
make run     # Build and run in QEMU
make clean   # Remove build artifacts
make rebuild # Clean and rebuild
```

### Build Structure

```
src/
├── boot/uefi/       # UEFI bootloader source
│   ├── main.c       # Bootloader entry point
│   ├── core/        # Memory allocation, logging, error handling
│   ├── io/          # ELF loader and filesystem
│   └── system/      # Framebuffer and memory map
└── kernel/          # Kernel source
    ├── main.c       # Kernel entry point
    ├── core/        # Core kernel utilities (output stream)
    ├── drivers/     # Device drivers (console, framebuffer, fonts)
    ├── mm/          # Memory management (PMM, heap, VM)
    ├── lib/         # Standard library functions
    └── arch/x86_64/ # Architecture-specific code
        ├── gdt/     # Global Descriptor Table
        ├── idt/     # Interrupt Descriptor Table
        ├── memory/  # Paging and memory management
        └── drivers/ # APIC driver

build/
├── boot/            # Final disk image and firmware copy
│   ├── uefi.img     # FAT32 disk image
│   └── OVMF_VARS.fd # Writable OVMF variables
├── uefi/            # Compiled bootloader objects
│   └── BOOTX64.EFI  # Final UEFI application
└── kernel/          # Compiled kernel objects
    └── kernel.elf   # Final kernel ELF binary

env/
├── toolchain/       # Cross-compiler toolchain
│   └── x86_64-elf/  # x86_64-elf-gcc, x86_64-elf-ld, etc.
├── firmware/        # OVMF firmware files
├── lib/             # Third-party libraries
│   └── gnu-efi/     # GNU-EFI library
└── config.mk        # Generated configuration file
```

## Running

Launch the OS in QEMU:

```bash
make run
```

This will:
1. Build the bootloader and kernel (if needed)
2. Create a FAT32 disk image with the bootloader and kernel
3. Launch QEMU with UEFI firmware (OVMF)
4. Boot into the OS

QEMU will use KVM acceleration (if available) and provide serial output to the terminal.

### QEMU Parameters
- **Memory**: 256 MB
- **Graphics**: UEFI GOP framebuffer
- **Firmware**: OVMF (UEFI)
- **Serial**: stdio (kernel logs visible in terminal)
- **Acceleration**: KVM enabled

## License

This project is licensed under the **GNU General Public License v2.0**. See [LICENSE](LICENSE) for details.

Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

## Acknowledgments

- [OSDev Wiki](https://wiki.osdev.org/) - Operating System Development Documentation
- [Intel SDM](https://www.intel.com/content/www/us/en/developer/articles/technical/intel-sdm.html) - Intel® 64 and IA-32 Architectures Software Developer’s Manual
- [UEFI Spec](https://uefi.org/specifications) - Unified Extensible Firmware Interface (UEFI) Specification
- [GNU-EFI](https://sourceforge.net/projects/gnu-efi/) - UEFI development library
- [OVMF](https://github.com/tianocore/tianocore.github.io/wiki/OVMF) - Open Virtual Machine Firmware (UEFI for QEMU)

