// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "core/alloc.h"
#include "core/error.h"
#include "core/log.h"
#include <efi.h>
#include <efilib.h>

void* BootAlloc(UINTN size)
{
    void* ptr = NULL;

    LogDebug(L"BootAlloc: Allocating %lu bytes\n", size);
    EFI_STATUS status = uefi_call_wrapper(BS->AllocatePool, 3, EfiLoaderData, size, &ptr);
    if (EFI_ERROR(status))
    {
        LogError(L"BootAlloc failed: size=%lu, status=0x%lx\n", size, status);
        BootPanic(BOOT_ERROR_MEMORY, L"Failed to allocate memory from pool");
        return NULL; // Never reached, but makes compiler happy
    }
    LogDebug(L"BootAlloc: Allocated %lu bytes at 0x%lx\n", size, (UINT64)ptr);

    return ptr;
}

void* BootAllocPages(UINTN pages, UINT64 max_address)
{
    EFI_PHYSICAL_ADDRESS addr = max_address;
    EFI_ALLOCATE_TYPE alloc_type;

    // Determine allocation strategy
    if (max_address == 0)
    {
        // Allocate anywhere
        alloc_type = AllocateAnyPages;
        LogDebug(L"BootAllocPages: Allocating %lu pages (anywhere)\n", pages);
    }
    else
    {
        // Allocate below max_address
        alloc_type = AllocateMaxAddress;
        LogDebug(L"BootAllocPages: Allocating %lu pages below 0x%lx\n", pages, max_address);
    }

    EFI_STATUS status =
            uefi_call_wrapper(BS->AllocatePages, 4, alloc_type, EfiLoaderData, pages, &addr);
    if (EFI_ERROR(status))
    {
        LogError(L"BootAllocPages failed: pages=%lu, max_addr=0x%lx, status=0x%lx\n", pages,
                 max_address, status);
        BootPanic(BOOT_ERROR_MEMORY, L"Failed to allocate physical pages");
        return NULL; // Never reached, but makes compiler happy
    }
    LogDebug(L"BootAllocPages: Allocated %lu pages at 0x%lx\n", pages, addr);

    return (void*)addr;
}

void BootFree(void* ptr)
{
    if (ptr == NULL)
    {
        LogWarn(L"BootFree: Attempted to free NULL pointer\n");
        return;
    }

    LogDebug(L"BootFree: Freeing memory at 0x%lx\n", (UINT64)ptr);
    EFI_STATUS status = uefi_call_wrapper(BS->FreePool, 1, ptr);
    if (EFI_ERROR(status))
    {
        LogError(L"BootFree failed: ptr=0x%lx, status=0x%lx\n", (UINT64)ptr, status);
        BootPanic(BOOT_ERROR_MEMORY, L"Failed to free memory");
    }
    LogDebug(L"BootFree: Successfully freed memory at 0x%lx\n", (UINT64)ptr);
}
