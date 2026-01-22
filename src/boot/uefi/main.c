// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "bootinfo.h"
#include "core/error.h"
#include "core/log.h"
#include "io/elf.h"
#include "system/framebuffer.h"
#include "system/memory.h"
#include <efi.h>
#include <efilib.h>

EFI_STATUS
efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE* SystemTable)
{
    InitializeLib(ImageHandle, SystemTable);

    SetLogLevel(LOG_INFO);

    LogInfo(L"Bootloader starting...\n");
    LogHexDebug(L"SystemTable->BootServices", (UINT64)SystemTable->BootServices);

    // Build BootInfo structure
    BootInfo bootinfo;
    FillFrameBufferInfo(&bootinfo);

    // Locate and load the kernel ELF file
    UINT64 kernel_entry = LoadELF(ImageHandle, L"EFI\\BOOT\\kernel.elf", &bootinfo);
    if (!kernel_entry)
    {
        LogError(L"Failed to load kernel.elf\n");
        return EFI_LOAD_ERROR;
    }
    LogHexInfo(L"Kernel loaded. Entry", kernel_entry);

    // Build memory map
    FillMemoryMap(&bootinfo, ImageHandle);

    // Exit Boot Services
    ExitBootServicesCorrectly(ImageHandle, &bootinfo);

    // Jump to kernel (SysV ABI: RDI = first argument)
    void (*KernelStart)(BootInfo*) = (void (*)(BootInfo*))kernel_entry;
    KernelStart(&bootinfo);

    // Kernel should never return
    BootPanic(BOOT_SUCCESS, L"Kernel returned unexpectedly!");
}
