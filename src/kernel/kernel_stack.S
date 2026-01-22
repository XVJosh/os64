# SPDX-License-Identifier: GPL-2.0-only
# Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

    .section .text

    .global kstack
    .extern kmain
kstack:
    leaq kernel_stack_top(%rip), %rsp   # Set up the stack pointer
    subq $8, %rsp                       # Align stack to 16 bytes
    call kmain                          # Do not modify rdi before kmain is called
halt:
    hlt
    jmp halt

    .section .bss
    .align 16

kernel_stack:
    .skip 16384  # 16 KB
kernel_stack_top:
