// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "drivers/video/console.h"
#include "core/ostream.h"
#include "drivers/video/fonts/font.h"
#include "drivers/video/framebuffer.h"
#include <stdint.h>

static void console_write(struct ostream* stream, const char* data, size_t size)
{
    for (size_t i = 0; i < size; i++)
    {
        con_put_char(data[i], 0xFFFFFF);
    }
}

static struct ostream console_stream = {.write = console_write};

static void recalculate_text_bounds(void);
static void clamp_cursor(void);

static struct
{
    font_t font;
    uint32_t cursor_x;
    uint32_t cursor_y;
    uint32_t cols;
    uint32_t rows;
    uint32_t scale_x;
    uint32_t scale_y;
    uint32_t line_spacing;
    uint32_t padding_left;
    uint32_t padding_top;
} console;

void con_init()
{
    font_init(&console.font);

    console.cursor_x = 0;
    console.cursor_y = 0;
    console.scale_x = 1;
    console.scale_y = 1;
    console.line_spacing = 4;
    console.padding_left = 8;
    console.padding_top = 8;

    uint32_t char_width = console.font.width * console.scale_x;
    uint32_t char_height = (console.font.height * console.scale_y) + console.line_spacing;

    console.cols = (fb_get_width() - console.padding_left * 2) / char_width;
    console.rows = (fb_get_height() - console.padding_top * 2) / char_height;
}

void con_put_char(char c, uint32_t color)
{
    // Handle newline
    if (c == '\n')
    {
        console.cursor_x = 0;
        console.cursor_y++;
        if (console.cursor_y >= console.rows)
        {
            console.cursor_y = console.rows - 1;
            con_scroll();
        }
        return;
    }

    // Handle carriage return
    if (c == '\r')
    {
        console.cursor_x = 0;
        return;
    }

    // Handle tab
    if (c == '\t')
    {
        console.cursor_x = (console.cursor_x + 4) & ~3; // Tab to next multiple of 4
        if (console.cursor_x >= console.cols)
        {
            console.cursor_x = 0;
            console.cursor_y++;
        }
        return;
    }

    // Get font glyph
    const uint8_t* glyph = font_get_glyph(&console.font, (uint8_t)c);
    if (!glyph)
    {
        return;
    }

    // Calculate screen position with line spacing and padding
    uint32_t base_x =
            console.padding_left + (console.cursor_x * console.font.width * console.scale_x);
    uint32_t base_y =
            console.padding_top +
            (console.cursor_y * ((console.font.height * console.scale_y) + console.line_spacing));

    // Render glyph with scaling
    uint32_t bytes_per_row = (console.font.width + 7) / 8;
    for (uint32_t row = 0; row < console.font.height; row++)
    {
        for (uint32_t col = 0; col < console.font.width; col++)
        {
            uint32_t byte_idx = col / 8;
            uint32_t bit_idx = 7 - (col % 8);

            uint32_t pixel_color;
            if (glyph[row * bytes_per_row + byte_idx] & (1 << bit_idx))
            {
                pixel_color = color; // Foreground
            }
            else
            {
                pixel_color = 0x00000000; // Background (black)
            }

            /* Draw scaled pixel */
            for (uint32_t sy = 0; sy < console.scale_y; sy++)
            {
                for (uint32_t sx = 0; sx < console.scale_x; sx++)
                {
                    uint32_t px = base_x + col * console.scale_x + sx;
                    uint32_t py = base_y + row * console.scale_y + sy;
                    fb_draw_pixel(px, py, pixel_color);
                }
            }
        }
    }

    // Advance cursor
    console.cursor_x++;
    if (console.cursor_x >= console.cols)
    {
        console.cursor_x = 0;
        console.cursor_y++;
        if (console.cursor_y >= console.rows)
        {
            console.cursor_y = console.rows - 1;
            con_scroll();
        }
    }
}

void con_put_string(const char* str, uint32_t color)
{
    while (*str)
    {
        con_put_char(*str++, color);
    }
}

void con_put_string_utf8(const char* str, uint32_t color)
{
    // while (*str)
    // {
    //     uint32_t codepoint = utf8_decode(&str);  // Advances str pointer
    //     con_put_char(codepoint, color);
    // }
}

void con_scroll()
{
    // TODO: Implement console scrolling
}

struct ostream* con_get_ostream(void)
{
    return &console_stream;
}

void con_set_cursor(uint32_t col, uint32_t row)
{
    if (col < console.cols)
    {
        console.cursor_x = col;
    }
    if (row < console.rows)
    {
        console.cursor_y = row;
    }
}

void con_get_cursor(uint32_t* col, uint32_t* row)
{
    if (col)
    {
        *col = console.cursor_x;
    }
    if (row)
    {
        *row = console.cursor_y;
    }
}

void con_get_cursor_bounds(uint32_t* cols, uint32_t* rows)
{
    if (cols)
    {
        *cols = console.cols;
    }
    if (rows)
    {
        *rows = console.rows;
    }
}

void con_set_font_scale(uint32_t scale_x, uint32_t scale_y)
{
    if (scale_x == 0 || scale_y == 0)
    {
        return;
    }

    console.scale_x = scale_x;
    console.scale_y = scale_y;

    recalculate_text_bounds();
    clamp_cursor();
}

void con_get_font_scale(uint32_t* scale_x, uint32_t* scale_y)
{
    if (scale_x)
    {
        *scale_x = console.scale_x;
    }
    if (scale_y)
    {
        *scale_y = console.scale_y;
    }
}

void con_set_line_spacing(uint32_t spacing)
{
    console.line_spacing = spacing;

    recalculate_text_bounds();
    clamp_cursor();
}

uint32_t con_get_line_spacing(void)
{
    return console.line_spacing;
}

void con_set_padding(uint32_t left, uint32_t top)
{
    console.padding_left = left;
    console.padding_top = top;

    recalculate_text_bounds();
    clamp_cursor();
}

void con_get_padding(uint32_t* left, uint32_t* top)
{
    if (left)
    {
        *left = console.padding_left;
    }
    if (top)
    {
        *top = console.padding_top;
    }
}

static void recalculate_text_bounds()
{
    uint32_t usable_width = fb_get_width() - (console.padding_left * 2);
    uint32_t usable_height = fb_get_height() - (console.padding_top * 2);

    uint32_t char_width = console.font.width * console.scale_x;
    uint32_t char_height = (console.font.height * console.scale_y) + console.line_spacing;

    console.cols = usable_width / char_width;
    console.rows = usable_height / char_height;
}

static void clamp_cursor()
{
    if (console.cursor_x >= console.cols)
    {
        console.cursor_x = console.cols - 1;
    }
    if (console.cursor_y >= console.rows)
    {
        console.cursor_y = console.rows - 1;
    }
}
