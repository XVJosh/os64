// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include <stdint.h>

typedef struct
{
    const uint8_t* data;
    const uint64_t size;
} font_blob_t;

extern const font_blob_t default_font;
