# SPDX-License-Identifier: GPL-2.0-only
# Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

    .section .rodata
    .align 8

font_psf_start:
    .incbin "assets/fonts/Lat2-Terminus16.psfu"
font_psf_end:

    .global default_font
default_font:
    .quad font_psf_start                # data
    .quad font_psf_end - font_psf_start # size
