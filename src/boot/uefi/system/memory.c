// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "memory.h"
#include "bootinfo.h"
#include "core/alloc.h"
#include "core/error.h"
#include "core/log.h"
#include <efi.h>
#include <efilib.h>

static EFI_MEMORY_DESCRIPTOR* g_uefi_mmap = NULL;
static UINTN g_uefi_mmap_size = 0;
static UINTN g_uefi_desc_size = 0;

void FillMemoryMap(BootInfo* bootinfo, EFI_HANDLE ImageHandle)
{
    EFI_STATUS status;

    LogInfo(L"Getting memory map...\n");

    EFI_MEMORY_DESCRIPTOR* mmap = NULL;
    UINTN mmap_size = 0;
    UINTN mmap_key;
    UINTN desc_size;
    UINT32 desc_ver;

    status = uefi_call_wrapper(BS->GetMemoryMap, 5, &mmap_size, mmap, &mmap_key, &desc_size,
                               &desc_ver);
    if (status != EFI_BUFFER_TOO_SMALL)
    {
        LogError(L"Failed to get memory map size (status: 0x%lx)\n", status);
        BootPanic(BOOT_ERROR_MMAP_FAILED, L"GetMemoryMap did not return BUFFER_TOO_SMALL");
    }

    mmap_size += 2 * desc_size;
    mmap = BootAlloc(mmap_size);

    status = uefi_call_wrapper(BS->GetMemoryMap, 5, &mmap_size, mmap, &mmap_key, &desc_size,
                               &desc_ver);
    if (EFI_ERROR(status))
    {
        LogError(L"Failed to get memory map (status: 0x%lx)\n", status);
        BootPanic(BOOT_ERROR_MMAP_FAILED, L"GetMemoryMap failed");
    }

    LogInfo(L"Raw memory map obtained.\n");

    // Save raw UEFI info for ExitBootServicesCorrectly
    g_uefi_mmap = mmap;
    g_uefi_mmap_size = mmap_size;
    g_uefi_desc_size = desc_size;

    UINTN entry_count = mmap_size / desc_size;
    bootinfo->mmap_entries = entry_count;
    bootinfo->mmap_descriptor_size = sizeof(MemoryMapEntry);

    // Allocate normalized mmap
    bootinfo->mmap = BootAlloc(entry_count * sizeof(MemoryMapEntry));

    // Convert entries
    EFI_MEMORY_DESCRIPTOR* desc = mmap;
    MemoryMapEntry* out = bootinfo->mmap;

    bootinfo->total_memory = 0;

    for (UINTN i = 0; i < entry_count; i++)
    {
        out[i].base = desc->PhysicalStart;
        out[i].length = desc->NumberOfPages * 4096;
        out[i].type = desc->Type;
        out[i].reserved = 0;

        if (desc->Type == EfiConventionalMemory || desc->Type == EfiBootServicesCode ||
            desc->Type == EfiBootServicesData)
        {
            bootinfo->total_memory += out[i].length;
        }

        desc = (EFI_MEMORY_DESCRIPTOR*)((uint8_t*)desc + desc_size);
    }

    LogInfo(L"Total usable memory: %lu bytes\n", bootinfo->total_memory);
}

void ExitBootServicesCorrectly(EFI_HANDLE ImageHandle, BootInfo* bootinfo)
{
    (void)bootinfo; // not needed here (for now)

    EFI_STATUS status;
    UINTN mmap_key;
    UINT32 desc_ver;

    LogInfo(L"Preparing to exit boot services...\n");

    EFI_MEMORY_DESCRIPTOR* mmap = g_uefi_mmap;
    UINTN mmap_size = g_uefi_mmap_size;
    UINTN desc_size = g_uefi_desc_size;

    for (int attempts = 0; attempts < 10; attempts++)
    {
        mmap_size = g_uefi_mmap_size;

        status = uefi_call_wrapper(BS->GetMemoryMap, 5, &mmap_size, mmap, &mmap_key, &desc_size,
                                   &desc_ver);
        if (status == EFI_BUFFER_TOO_SMALL)
        {
            LogWarn(L"Memory map buffer too small (need %lu), reallocating...\n", mmap_size);

            // Allocate a larger buffer (the old one will be reclaimed when boot services exit)
            g_uefi_mmap_size = mmap_size + 4 * desc_size;
            mmap = BootAlloc(g_uefi_mmap_size);

            g_uefi_mmap = mmap;

            continue;
        }
        else if (EFI_ERROR(status))
        {
            LogError(L"Failed to get final memory map (status: 0x%lx)\n", status);
            BootPanic(BOOT_ERROR_MMAP_FAILED, L"GetMemoryMap failed during ExitBootServices");
        }

        status = uefi_call_wrapper(BS->ExitBootServices, 2, ImageHandle, mmap_key);
        if (status == EFI_SUCCESS)
        {
            return;
        }

        // If ExitBootServices failed because map changed, retry
        if (status == EFI_INVALID_PARAMETER)
        {
            // Memory map changed, just loop and try GetMemoryMap again
            continue;
        }
        else
        {
            LogError(L"ExitBootServices failed (status: 0x%lx)\n", status);
            BootPanic(BOOT_ERROR_EXIT_BS_FAILED, L"ExitBootServices failed with unexpected error");
        }
    }

    LogError(L"Failed to exit boot services after 10 attempts.\n");
    BootPanic(BOOT_ERROR_EXIT_BS_FAILED, L"ExitBootServices retry limit exceeded");
}
