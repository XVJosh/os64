// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "drivers/video/fonts/font.h"
#include "drivers/video/fonts/font_data.h"
#include <stdint.h>

#define PSF2_MAGIC0 0x72
#define PSF2_MAGIC1 0xb5
#define PSF2_MAGIC2 0x4a
#define PSF2_MAGIC3 0x86

// Bits used in flags
#define PSF2_HAS_UNICODE_TABLE 0x01

// Max version recognized so far
#define PSF2_MAXVERSION 0

// UTF8 separators
#define PSF2_SEPARATOR 0xFF
#define PSF2_STARTSEQ 0xFE

/**
 * PSF2 header structure.
 *
 * @note https://aeb.win.tue.nl/linux/kbd/font-formats-1.html
 */
typedef struct
{
    uint8_t magic[4];
    uint32_t version;
    uint32_t headersize;
    uint32_t flags;
    uint32_t length;
    uint32_t charsize;
    uint32_t height;
    uint32_t width;
} __attribute__((packed)) PSF2_Header;

void font_init(font_t* font)
{
    font_load_psf2(font, default_font.data);
}

int font_load_psf2(font_t* font, const uint8_t* psf_data)
{
    if (!font || !psf_data)
    {
        return 0;
    }

    PSF2_Header* header = (PSF2_Header*)psf_data;

    /* Verify PSF2 magic number */
    if (header->magic[0] != PSF2_MAGIC0 || header->magic[1] != PSF2_MAGIC1 ||
        header->magic[2] != PSF2_MAGIC2 || header->magic[3] != PSF2_MAGIC3)
    {
        return 0;
    }

    font->width = header->width;
    font->height = header->height;
    font->numglyphs = header->length;
    font->bytes_per_glyph = header->charsize;
    font->glyph_data = (uint8_t*)(psf_data + header->headersize);

    return 1;
}

const uint8_t* font_get_glyph(font_t* font, uint32_t codepoint)
{
    if (!font || !font->glyph_data)
    {
        return 0;
    }

    // For now: direct indexing only (ignore unicode table)
    // Treat codepoint as glyph index
    if (codepoint >= font->numglyphs)
    {
        codepoint = 0; // Return glyph 0 as fallback (usually a box/replacement char)
    }

    return font->glyph_data + (codepoint * font->bytes_per_glyph);
}
