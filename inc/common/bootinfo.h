// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include <stdint.h>

typedef struct
{
    uint64_t base;
    uint64_t length;
    uint32_t type;
    uint32_t reserved;
} MemoryMapEntry;

typedef struct
{
    uint64_t framebuffer_base;
    uint32_t framebuffer_width;
    uint32_t framebuffer_height;
    uint32_t framebuffer_pitch;
    uint32_t framebuffer_pixel_format;

    MemoryMapEntry* mmap;
    uint64_t mmap_entries;
    uint64_t mmap_descriptor_size;

    uint64_t total_memory;

    uint64_t kernel_start;
    uint64_t kernel_end;
} BootInfo;
