// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "system/framebuffer.h"
#include "bootinfo.h"
#include "core/error.h"
#include "core/log.h"
#include <efi.h>
#include <efilib.h>
#include <efiprot.h>

void FillFrameBufferInfo(BootInfo* bootinfo)
{
    LogInfo(L"Setting up framebuffer info...\n");
    EFI_GRAPHICS_OUTPUT_PROTOCOL* gop;
    EFI_STATUS status = uefi_call_wrapper(BS->LocateProtocol, 3, &gEfiGraphicsOutputProtocolGuid,
                                          NULL, (void**)&gop);
    if (EFI_ERROR(status))
    {
        LogError(L"Could not find GOP protocol (status: 0x%lx)\n", status);
        BootPanic(BOOT_ERROR_FRAMEBUFFER_FAILED, L"Graphics Output Protocol not found");
    }

    EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE* mode = gop->Mode;
    bootinfo->framebuffer_base = mode->FrameBufferBase;
    bootinfo->framebuffer_width = mode->Info->HorizontalResolution;
    bootinfo->framebuffer_height = mode->Info->VerticalResolution;
    bootinfo->framebuffer_pitch =
            mode->Info->PixelsPerScanLine * sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL);
    bootinfo->framebuffer_pixel_format = mode->Info->PixelFormat;

    LogInfo(L"Framebuffer: %ux%u at 0x%lx\n", bootinfo->framebuffer_width,
            bootinfo->framebuffer_height, bootinfo->framebuffer_base);
    LogInfo(L"Framebuffer pitch: %u bytes\n", bootinfo->framebuffer_pitch);
    LogInfo(L"Framebuffer pixel format: %u\n", bootinfo->framebuffer_pixel_format);
}
