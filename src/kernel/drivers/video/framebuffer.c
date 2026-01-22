// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "drivers/video/framebuffer.h"
#include "bootinfo.h"
#include <stdint.h>

extern BootInfo* g_boot_info;

static uint32_t* buffer;
static uint32_t width;
static uint32_t height;
static uint32_t pitch;
static uint32_t stride;

int fb_init(void)
{
    if (!g_boot_info->framebuffer_base || g_boot_info->framebuffer_width == 0 ||
        g_boot_info->framebuffer_height == 0 || g_boot_info->framebuffer_pitch == 0)
    {
        return 0;
    }

    buffer = (uint32_t*)g_boot_info->framebuffer_base;
    width = g_boot_info->framebuffer_width;
    height = g_boot_info->framebuffer_height;
    pitch = g_boot_info->framebuffer_pitch;
    stride = pitch / sizeof(uint32_t);

    return 1;
}

void fb_clear_screen(uint32_t color)
{
    uint32_t* ptr = buffer;
    uint32_t* end = buffer + (stride * height);

    while (ptr < end)
    {
        *ptr++ = color;
    }
}

void fb_draw_pixel(uint32_t x, uint32_t y, uint32_t color)
{
    if (x < width && y < height)
    {
        buffer[y * stride + x] = color;
    }
}

void fb_draw_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t color)
{
    if (x >= width || y >= height)
    {
        return;
    }

    uint32_t x_end = (x + w > width) ? width : x + w;
    uint32_t y_end = (y + h > height) ? height : y + h;

    for (uint32_t py = y; py < y_end; py++)
    {
        uint32_t* row = buffer + py * stride;
        for (uint32_t px = x; px < x_end; px++)
        {
            row[px] = color;
        }
    }
}

uint32_t* fb_get_buffer(void)
{
    return buffer;
}

uint32_t fb_get_width(void)
{
    return width;
}

uint32_t fb_get_height(void)
{
    return height;
}

uint32_t fb_get_pitch(void)
{
    return pitch;
}

uint32_t fb_get_stride(void)
{
    return stride;
}
