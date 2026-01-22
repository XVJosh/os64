// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include <stdint.h>

struct ostream;

/**
 * Initialize the console subsystem.
 */
void con_init();

/**
 * Put a character at the current cursor position with the specified color.
 *
 * @param c The character to draw.
 * @param color The color of the character.
 */
void con_put_char(char c, uint32_t color);

/**
 * Put a string starting at the current cursor position with the specified color.
 *
 * @param str The string to draw.
 * @param color The color of the string.
 */
void con_put_string(const char* str, uint32_t color);

/**
 * Put a UTF-8 encoded string starting at the current cursor position with the specified color.
 *
 * @param str The UTF-8 string to draw.
 * @param color The color of the string.
 */
void con_put_string_utf8(const char* str, uint32_t color);

/**
 * Scroll the console up by one line.
 */
void con_scroll();

/**
 * Get the console output stream.
 *
 * @return Pointer to the console ostream.
 */
struct ostream* con_get_ostream(void);

/**
 * Set the cursor position.
 *
 * @param col The column position.
 * @param row The row position.
 */
void con_set_cursor(uint32_t col, uint32_t row);

/**
 * Get the cursor position.
 *
 * @param col Pointer to store the column position.
 * @param row Pointer to store the row position.
 */
void con_get_cursor(uint32_t* col, uint32_t* row);

/**
 * Get the maximum number of columns and rows for text rendering.
 *
 * @param cols Pointer to store the number of max columns.
 * @param rows Pointer to store the number of max rows.
 */
void con_get_cursor_bounds(uint32_t* cols, uint32_t* rows);

/**
 * Set the font scaling factors.
 *
 * @param scale_x Horizontal scaling factor.
 * @param scale_y Vertical scaling factor.
 */
void con_set_font_scale(uint32_t scale_x, uint32_t scale_y);

/**
 * Get the font scaling factors.
 *
 * @param scale_x Horizontal scaling factor.
 * @param scale_y Vertical scaling factor.
 */
void con_get_font_scale(uint32_t* scale_x, uint32_t* scale_y);

/**
 * Set the line spacing in pixels.
 *
 * @param spacing The number of pixels between lines.
 */
void con_set_line_spacing(uint32_t spacing);

/**
 * Get the line spacing in pixels.
 *
 * @return The number of pixels between lines.
 */
uint32_t con_get_line_spacing(void);

/**
 * Set the padding in pixels.
 *
 * @param left Left padding in pixels.
 * @param top Top padding in pixels.
 */
void con_set_padding(uint32_t left, uint32_t top);

/**
 * Get the padding in pixels.
 *
 * @param left Pointer to store left padding in pixels.
 * @param top Pointer to store top padding in pixels.
 */
void con_get_padding(uint32_t* left, uint32_t* top);
