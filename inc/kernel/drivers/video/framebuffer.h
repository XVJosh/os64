// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include <stdint.h>

/**
 * Initialize the framebuffer.
 *
 * @return 1 on success, 0 on failure.
 */
int fb_init(void);

/**
 * Clear the framebuffer with the specified color.
 *
 * @param color The color to fill the framebuffer with.
 */
void fb_clear_screen(uint32_t color);

/**
 * Draw a pixel at the specified coordinates with the given color.
 *
 * @param x The x coordinate.
 * @param y The y coordinate.
 * @param color The color of the pixel.
 */
void fb_draw_pixel(uint32_t x, uint32_t y, uint32_t color);

/**
 * Fill a rectangle at the specified coordinates with the given color.
 *
 * @param x The x coordinate of the top-left corner.
 * @param y The y coordinate of the top-left corner.
 * @param w The width of the rectangle.
 * @param h The height of the rectangle.
 * @param color The color to fill the rectangle with.
 */
void fb_draw_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t color);

/**
 * Get the framebuffer pointer.
 */
uint32_t* fb_get_buffer(void);

/**
 * Get the framebuffer width.
 */
uint32_t fb_get_width(void);

/**
 * Get the framebuffer height.
 */
uint32_t fb_get_height(void);

/**
 * Get the framebuffer pitch.
 */
uint32_t fb_get_pitch(void);

/**
 * Get the framebuffer stride.
 */
uint32_t fb_get_stride(void);
