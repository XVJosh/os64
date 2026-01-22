// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include "bootinfo.h"
#include <efi.h>

/**
 * Fill the framebuffer information in the provided BootInfo structure.
 *
 * @param bootinfo Pointer to the BootInfo structure to fill
 */
void FillFrameBufferInfo(BootInfo* bootinfo);
