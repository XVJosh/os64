// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "core/error.h"
#include <efi.h>
#include <efilib.h>

const CHAR16* BootErrorToString(BootError error)
{
    switch (error)
    {
        case BOOT_SUCCESS:
            return L"SUCCESS";
        case BOOT_ERROR_MEMORY:
            return L"MEMORY_ERROR";
        case BOOT_ERROR_FILE_NOT_FOUND:
            return L"FILE_NOT_FOUND";
        case BOOT_ERROR_INVALID_ELF:
            return L"INVALID_ELF";
        case BOOT_ERROR_EXIT_BS_FAILED:
            return L"EXIT_BOOT_SERVICES_FAILED";
        case BOOT_ERROR_MMAP_FAILED:
            return L"MEMORY_MAP_FAILED";
        case BOOT_ERROR_FRAMEBUFFER_FAILED:
            return L"FRAMEBUFFER_FAILED";
        default:
            return L"UNKNOWN_ERROR";
    }
}

void BootPanic(BootError error, const CHAR16* message)
{
    Print(L"\n\n");
    Print(L"================\n");
    Print(L"BOOTLOADER PANIC\n");
    Print(L"================\n");
    Print(L"Error Code: %d (%s)\n", error, BootErrorToString(error));
    Print(L"Message:    %s\n", message);
    Print(L"================\n");
    Print(L"\n");
    Print(L"System halted. Please reboot.\n");

    for (;;)
    {
        // Halt CPU
        asm volatile("hlt");
    }
}
