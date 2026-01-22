// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "io/filesystem.h"
#include "core/alloc.h"
#include "core/error.h"
#include "core/log.h"
#include <efi.h>
#include <efilib.h>
#include <efiprot.h>

static EFI_SIMPLE_FILE_SYSTEM_PROTOCOL* g_fs = NULL; // Cached file system protocol
static EFI_FILE_PROTOCOL* g_root = NULL;             // Cached root directory

// Initialize filesystem
static BootError InitFilesystem(EFI_HANDLE ImageHandle)
{
    if (g_fs && g_root)
    {
        // Already initialized
        return BOOT_SUCCESS;
    }

    EFI_STATUS status;

    LogInfo(L"Locating file system protocol...\n");
    status = uefi_call_wrapper(BS->LocateProtocol, 3, &gEfiSimpleFileSystemProtocolGuid, NULL,
                               (void**)&g_fs);
    if (EFI_ERROR(status))
    {
        LogError(L"No SimpleFS protocol found (status: 0x%lx)\n", status);
        return BOOT_ERROR_FILE_NOT_FOUND;
    }
    LogInfo(L"File system protocol found\n");

    LogInfo(L"Opening volume...\n");
    status = uefi_call_wrapper(g_fs->OpenVolume, 2, g_fs, &g_root);
    if (EFI_ERROR(status))
    {
        LogError(L"Failed to open volume (status: 0x%lx)\n", status);
        return BOOT_ERROR_FILE_NOT_FOUND;
    }
    LogInfo(L"Volume opened\n");

    return BOOT_SUCCESS;
}

BootError OpenFile(EFI_HANDLE ImageHandle, const CHAR16* path, FileHandle* out)
{
    if (!path || !out)
    {
        return BOOT_ERROR_FILE_NOT_FOUND;
    }

    BootError err = InitFilesystem(ImageHandle);
    if (err != BOOT_SUCCESS)
    {
        return err;
    }

    EFI_STATUS status;
    EFI_FILE_PROTOCOL* file;

    LogInfo(L"Opening file: %s\n", path);
    status =
            uefi_call_wrapper(g_root->Open, 5, g_root, &file, (CHAR16*)path, EFI_FILE_MODE_READ, 0);
    if (EFI_ERROR(status))
    {
        LogError(L"Failed to open file (status: 0x%lx)\n", status);
        return BOOT_ERROR_FILE_NOT_FOUND;
    }

    // Get file size
    UINTN info_size = sizeof(EFI_FILE_INFO) + 256;
    EFI_FILE_INFO* info = BootAlloc(info_size);

    status = uefi_call_wrapper(file->GetInfo, 4, file, &gEfiFileInfoGuid, &info_size, info);
    if (EFI_ERROR(status))
    {
        LogError(L"Failed to get file info (status: 0x%lx)\n", status);
        BootFree(info);
        uefi_call_wrapper(file->Close, 1, file);
        return BOOT_ERROR_FILE_NOT_FOUND;
    }

    out->file = file;
    out->size = info->FileSize;

    BootFree(info);

    LogInfo(L"File opened (size: %lu bytes)\n", out->size);

    return BOOT_SUCCESS;
}

BootError ReadFile(FileHandle* handle, void* buffer, UINT64 size)
{
    if (!handle || !handle->file || !buffer)
    {
        return BOOT_ERROR_FILE_NOT_FOUND;
    }

    EFI_STATUS status;
    UINTN read_size = size;

    status = uefi_call_wrapper(handle->file->Read, 3, handle->file, &read_size, buffer);
    if (EFI_ERROR(status))
    {
        LogError(L"Failed to read file (status: 0x%lx)\n", status);
        return BOOT_ERROR_FILE_NOT_FOUND;
    }

    if (read_size != size)
    {
        LogError(L"Partial read: expected %lu, got %lu bytes\n", size, read_size);
        return BOOT_ERROR_FILE_NOT_FOUND;
    }

    return BOOT_SUCCESS;
}

BootError SeekFile(FileHandle* handle, UINT64 position)
{
    if (!handle || !handle->file)
    {
        return BOOT_ERROR_FILE_NOT_FOUND;
    }

    EFI_STATUS status = uefi_call_wrapper(handle->file->SetPosition, 2, handle->file, position);
    if (EFI_ERROR(status))
    {
        LogError(L"Failed to seek file (status: 0x%lx)\n", status);
        return BOOT_ERROR_FILE_NOT_FOUND;
    }

    return BOOT_SUCCESS;
}

void CloseFile(FileHandle* handle)
{
    if (handle && handle->file)
    {
        uefi_call_wrapper(handle->file->Close, 1, handle->file);
        handle->file = NULL;
        handle->size = 0;
    }
}
