/* SPDX-License-Identifier: GPL-2.0-only */
/* Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com> */

OUTPUT_FORMAT(elf64-x86-64)
ENTRY(kstack)

SECTIONS
{
    . = 0x100000; /* Load at 1 MiB */

    .text : {
        *(.text*)
    }

    .rodata : {
        *(.rodata*)
    }

    .data : {
        *(.data*)
    }

    .bss : {
        *(.bss*)
        *(COMMON)
    }
}
