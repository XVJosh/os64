// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include "bootinfo.h"
#include <efi.h>

/**
 * Fill the memory map information in the provided BootInfo structure.
 *
 * @param bootinfo Pointer to the BootInfo structure to fill
 * @param ImageHandle The EFI image handle of the running bootloader
 */
void FillMemoryMap(BootInfo* bootinfo, EFI_HANDLE ImageHandle);

/**
 * Exit UEFI boot services correctly, ensuring the memory map is up to date.
 *
 * @param ImageHandle The EFI image handle of the running bootloader
 * @param bootinfo Pointer to the BootInfo structure (not used currently)
 */
void ExitBootServicesCorrectly(EFI_HANDLE ImageHandle, BootInfo* bootinfo);
