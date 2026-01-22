// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "core/ostream.h"
#include "drivers/video/console.h"
#include "lib/string.h"
#include <stdarg.h>
#include <stdint.h>

static inline void kwrite(const char* data, size_t size);
static void kwrite_decimal(long long value);
static void kwrite_hex(unsigned long long value, int prefix);

struct ostream* kstdout;

void ostream_init(void)
{
    kstdout = con_get_ostream();
}

void kprint(const char* str)
{
    kwrite(str, strlen(str));
}

void kprintf(const char* format, ...)
{
    va_list args;
    va_start(args, format);

    const char* segment_start = format;
    const char* cursor = format;

    while (*cursor)
    {
        if (*cursor != '%')
        {
            cursor++;
            continue;
        }

        if (segment_start != cursor)
        {
            kwrite(segment_start, (size_t)(cursor - segment_start));
        }

        cursor++;
        char spec = *cursor ? *cursor : '\0';

        switch (spec)
        {
            case '%': // literal '%'
            {
                kwrite("%", 1);
                break;
            }
            case 's': // string
            {
                const char* str = va_arg(args, const char*);
                if (!str)
                {
                    str = "(null)";
                }
                kwrite(str, strlen(str));
                break;
            }
            case 'c': // character
            {
                char c = (char)va_arg(args, int);
                kwrite(&c, 1);
                break;
            }
            case 'd': // signed decimal
            {
                int val = va_arg(args, int);
                kwrite_decimal((long long)val);
                break;
            }
            case 'u': // unsigned decimal
            {
                unsigned int val = va_arg(args, unsigned int);
                kwrite_decimal((long long)val);
                break;
            }
            case 'x': // hexadecimal
            {
                unsigned int val = va_arg(args, unsigned int);
                kwrite_hex((unsigned long long)val, 0);
                break;
            }
            case 'p': // pointer
            {
                uintptr_t ptr = (uintptr_t)va_arg(args, void*);
                kwrite_hex((unsigned long long)ptr, 1);
                break;
            }
            default:
            {
                kwrite("%", 1);
                if (spec)
                {
                    kwrite(&spec, 1);
                }
                else
                {
                    cursor--;
                }
                break;
            }
        }

        if (*cursor)
        {
            cursor++;
        }
        segment_start = cursor;
    }

    if (segment_start != cursor)
    {
        kwrite(segment_start, (size_t)(cursor - segment_start));
    }

    va_end(args);
}

static inline void kwrite(const char* data, size_t size)
{
    kstdout->write(kstdout, data, size);
}

static void kwrite_decimal(long long value)
{
    char buffer[32];
    size_t idx = sizeof(buffer);
    unsigned long long uval;

    if (value < 0)
    {
        uval = (unsigned long long)(-(value + 1)) + 1; // Avoid UB on INT64_MIN
    }
    else
    {
        uval = (unsigned long long)value;
    }

    do
    {
        buffer[--idx] = '0' + (uval % 10);
        uval /= 10;
    } while (uval && idx > 0);

    if (value < 0 && idx > 0)
    {
        buffer[--idx] = '-';
    }

    kwrite(buffer + idx, sizeof(buffer) - idx);
}

static void kwrite_hex(unsigned long long value, int prefix)
{
    char buffer[18];
    size_t idx = sizeof(buffer);

    do
    {
        unsigned digit = value & 0xF;
        buffer[--idx] = (digit < 10) ? (char)('0' + digit) : (char)('a' + digit - 10);
        value >>= 4;
    } while (value && idx > 0);

    if (prefix && idx > 1)
    {
        buffer[--idx] = 'x';
        buffer[--idx] = '0';
    }

    kwrite(buffer + idx, sizeof(buffer) - idx);
}
