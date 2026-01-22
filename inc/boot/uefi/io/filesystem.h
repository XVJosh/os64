// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include "core/error.h"
#include <efi.h>

/**
 * File handle structure.
 */
typedef struct
{
    EFI_FILE_PROTOCOL* file;
    UINT64 size;
} FileHandle;

/**
 * Open a file at the given path.
 *
 * @param ImageHandle The EFI image handle
 * @param path The path to the file
 * @param out Pointer to FileHandle to populate
 * @return BootError indicating success or failure
 */
BootError OpenFile(EFI_HANDLE ImageHandle, const CHAR16* path, FileHandle* out);

/**
 * Read data from a file.
 *
 * @param handle Pointer to FileHandle
 * @param buffer Buffer to read data into
 * @param size Number of bytes to read
 * @return BootError indicating success or failure
 */
BootError ReadFile(FileHandle* handle, void* buffer, UINT64 size);

/**
 * Seek to a position in a file.
 *
 * @param handle Pointer to FileHandle
 * @param position Position to seek to
 * @return BootError indicating success or failure
 */
BootError SeekFile(FileHandle* handle, UINT64 position);

/**
 * Close a file.
 *
 * @param handle Pointer to FileHandle
 */
void CloseFile(FileHandle* handle);
