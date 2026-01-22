// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include "bootinfo.h"
#include <efi.h>
#include <stdint.h>

/**
 * ELF header structure.
 * 
 * @note https://www.sco.com/developers/gabi/latest/ch4.eheader.html
 */
typedef struct
{
    unsigned char e_ident[16];
    uint16_t e_type;
    uint16_t e_machine;
    uint32_t e_version;
    uint64_t e_entry;
    uint64_t e_phoff;
    uint64_t e_shoff;
    uint32_t e_flags;
    uint16_t e_ehsize;
    uint16_t e_phentsize;
    uint16_t e_phnum;
    uint16_t e_shentsize;
    uint16_t e_shnum;
    uint16_t e_shstrndx;
} Elf64_Ehdr;

/**
 * Program header structure.
 * 
 * @note https://www.sco.com/developers/gabi/latest/ch5.pheader.html
 */
typedef struct
{
    uint32_t p_type;
    uint32_t p_flags;
    uint64_t p_offset;
    uint64_t p_vaddr;
    uint64_t p_paddr;
    uint64_t p_filesz;
    uint64_t p_memsz;
    uint64_t p_align;
} Elf64_Phdr;

/**
 * Load an ELF file from a given path and return its entry point.
 *
 * @param ImageHandle The UEFI image handle
 * @param KernelPath The path to the ELF kernel file
 * @param bootinfo Pointer to BootInfo structure to populate
 * @return The entry point address of the loaded ELF file
 */
uint64_t LoadELF(EFI_HANDLE ImageHandle, CHAR16* KernelPath, BootInfo* bootinfo);
