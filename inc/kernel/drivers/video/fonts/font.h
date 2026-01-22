// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include <stdint.h>

/**
 * Font structure representing a loaded bitmap font.
 */
typedef struct
{
    uint32_t width;
    uint32_t height;
    uint32_t numglyphs;
    uint32_t bytes_per_glyph;
    uint8_t* glyph_data; // Raw bitmap data
} font_t;

/**
 * Initialize a font_t structure to default values.
 *
 * @param font Pointer to font_t structure to initialize.
 */
void font_init(font_t* font);

/**
 * Load a PSF2 font from memory.
 *
 * @param font Pointer to font_t structure to populate.
 * @param psf_data Pointer to PSF2 font data in memory.
 * @return 0 on failure, 1 on success.
 */
int font_load_psf2(font_t* font, const uint8_t* psf_data);

/**
 * Get the glyph bitmap for a given Unicode codepoint.
 * Fall back to index if no unicode table present.
 *
 * @param font Pointer to loaded font_t structure.
 * @param codepoint Unicode codepoint to retrieve.
 * @return Pointer to glyph bitmap data, or NULL if not found.
 */
const uint8_t* font_get_glyph(font_t* font, uint32_t codepoint);
