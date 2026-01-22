// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include <stddef.h>
#include <stdint.h>

struct ostream
{
    void (*write)(struct ostream*, const char* data, size_t size);
};

extern struct ostream* kstdout;

/**
 * Initialize the ostream subsystem.
 */
void ostream_init(void);

/**
 * Print a string to the kernel output.
 *
 * @param str The string to print.
 */
void kprint(const char* str);

/**
 * Print a formatted string to the kernel output.
 *
 * @param format The format string.
 * @param ... The values to format.
 */
void kprintf(const char* format, ...);
