// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include <efi.h>

/**
 * Allocate memory from the UEFI pool.
 *
 * @param size Size in bytes to allocate
 * @return Pointer to allocated memory, or NULL on failure
 *
 * @note Memory must be freed with BootFree(),
 * and is only valid while Boot Services are active.
 */
void* BootAlloc(UINTN size);

/**
 * Allocate contiguous physical pages.
 * 
 * @param pages Number of 4KB pages to allocate
 * @param max_address Maximum physical address (or 0 for any address)
 * @return Pointer to allocated pages, or NULL on failure
 * 
 * @note UEFI does not provide a method to free pages.
 */
void* BootAllocPages(UINTN pages, UINT64 max_address);

/**
 * Free memory previously allocated with BootAlloc().
 *
 * @param ptr Pointer returned by BootAlloc()
 */
void BootFree(void* ptr);
