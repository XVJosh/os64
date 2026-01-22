// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include <efi.h>

typedef enum
{
    BOOT_SUCCESS = 0,
    BOOT_ERROR_MEMORY,
    BOOT_ERROR_FILE_NOT_FOUND,
    BOOT_ERROR_INVALID_ELF,
    BOOT_ERROR_EXIT_BS_FAILED,
    BOOT_ERROR_MMAP_FAILED,
    BOOT_ERROR_FRAMEBUFFER_FAILED,
} BootError;

/**
 * Convert BootError code to a human-readable string.
 *
 * @param error BootError code
 * @return Corresponding string representation
 */
const CHAR16* BootErrorToString(BootError error);

/**
 * Print error information and halt the system.
 *
 * @param error BootError code
 * @param message Additional message to display
 */
void BootPanic(BootError error, const CHAR16* message);
