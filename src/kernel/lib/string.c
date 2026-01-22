// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "lib/string.h"

size_t strlen(const char* str)
{
    size_t len = 0;
    while (str[len] != '\0')
    {
        len++;
    }
    return len;
}
