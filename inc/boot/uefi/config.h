// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once

#define KERNEL_PATH L"EFI\\BOOT\\kernel.elf"
#define KERNEL_LOAD_BASE 0x100000

#define MEMORY_MAP_EXTRA_DESCRIPTORS 4
#define MAX_EXIT_BS_ATTEMPTS 10

#define UEFI_LOG_PREFIX L"[UEFI] "
