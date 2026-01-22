// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "elf.h"
#include "bootinfo.h"
#include "core/alloc.h"
#include "core/error.h"
#include "core/log.h"
#include "io/filesystem.h"
#include <efi.h>
#include <efilib.h>
#include <efiprot.h>

uint64_t LoadELF(EFI_HANDLE ImageHandle, CHAR16* KernelPath, BootInfo* bootinfo)
{
    EFI_STATUS status;
    BootError err;

    FileHandle file;
    err = OpenFile(ImageHandle, KernelPath, &file);
    if (err != BOOT_SUCCESS)
    {
        BootPanic(err, L"Failed to open ELF file");
    }

    LogInfo(L"Reading ELF header...\n");
    Elf64_Ehdr ehdr;
    err = ReadFile(&file, &ehdr, sizeof(ehdr));
    if (err != BOOT_SUCCESS)
    {
        CloseFile(&file);
        BootPanic(BOOT_ERROR_INVALID_ELF, L"Failed to read ELF header");
    }

    if (ehdr.e_ident[0] != 0x7F || ehdr.e_ident[1] != 'E' || ehdr.e_ident[2] != 'L' ||
        ehdr.e_ident[3] != 'F')
    {
        LogError(L"Invalid ELF magic: 0x%02x%02x%02x%02x\n", ehdr.e_ident[0], ehdr.e_ident[1],
                 ehdr.e_ident[2], ehdr.e_ident[3]);
        BootPanic(BOOT_ERROR_INVALID_ELF, L"Invalid ELF magic bytes");
    }
    LogInfo(L"Valid ELF header found\n");

    LogInfo(L"Reading program headers (%u headers)...\n", ehdr.e_phnum);
    err = SeekFile(&file, ehdr.e_phoff);
    if (err != BOOT_SUCCESS)
    {
        LogError(L"Failed to seek to program headers\n");
        CloseFile(&file);
        BootPanic(BOOT_ERROR_INVALID_ELF, L"Cannot seek to program headers");
    }

    UINTN ph_size = ehdr.e_phnum * ehdr.e_phentsize;
    Elf64_Phdr* phdrs = BootAlloc(ph_size);
    err = ReadFile(&file, phdrs, ph_size);
    if (err != BOOT_SUCCESS)
    {
        LogError(L"Failed to read program headers\n");
        CloseFile(&file);
        BootPanic(BOOT_ERROR_INVALID_ELF, L"Cannot read program headers");
    }

    uint64_t kernel_start = ~0ULL;
    uint64_t kernel_end = 0;

    LogInfo(L"Loading segments...\n");
    for (UINTN i = 0; i < ehdr.e_phnum; i++)
    {
        Elf64_Phdr* ph = &phdrs[i]; // current program header
        if (ph->p_type != 1)
        {
            continue; // only load PT_LOAD segments
        }

        // track segment bounds
        uint64_t seg_start = ph->p_paddr;
        uint64_t seg_end = ph->p_paddr + ph->p_memsz;

        if (seg_start < kernel_start)
        {
            kernel_start = seg_start;
        }
        if (seg_end > kernel_end)
        {
            kernel_end = seg_end;
        }

        LogInfo(L"Loading segment %u at 0x%lx (size: 0x%lx)\n", i, ph->p_paddr, ph->p_memsz);
        UINTN pages = (ph->p_memsz + 0xFFF) / 0x1000;
        EFI_PHYSICAL_ADDRESS addr = ph->p_paddr;
        status = uefi_call_wrapper(BS->AllocatePages, 4, AllocateAddress, EfiLoaderData, pages,
                                   &addr);
        if (EFI_ERROR(status))
        {
            LogError(L"AllocatePages failed at 0x%lx (status: 0x%lx)\n", ph->p_paddr, status);
            CloseFile(&file);
            BootPanic(BOOT_ERROR_MEMORY, L"Cannot allocate memory for kernel segment");
        }

        err = SeekFile(&file, ph->p_offset);
        if (err != BOOT_SUCCESS)
        {
            LogError(L"Failed to seek to segment offset\n");
            CloseFile(&file);
            BootPanic(BOOT_ERROR_INVALID_ELF, L"Cannot seek to segment data");
        }

        err = ReadFile(&file, (void*)ph->p_paddr, ph->p_filesz);
        if (err != BOOT_SUCCESS)
        {
            LogError(L"Failed to read segment data\n");
            CloseFile(&file);
            BootPanic(BOOT_ERROR_INVALID_ELF, L"Cannot read segment data from file");
        }

        UINTN bss_size = ph->p_memsz - ph->p_filesz;
        if (bss_size > 0)
        {
            LogInfo(L"Zeroing BSS (size: 0x%lx)\n", bss_size);
            void* bss_start = (void*)(ph->p_paddr + ph->p_filesz);
            BS->SetMem(bss_start, bss_size, 0);
        }
    }

    bootinfo->kernel_start = kernel_start;
    bootinfo->kernel_end = kernel_end;

    LogInfo(L"Kernel start: 0x%lx, end: 0x%lx\n", kernel_start, kernel_end);
    LogInfo(L"ELF loading complete\n");

    CloseFile(&file);

    return ehdr.e_entry;
}
