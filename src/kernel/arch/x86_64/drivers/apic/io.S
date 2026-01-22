# SPDX-License-Identifier: GPL-2.0-only
# Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

# Intel SDM Vol. 2B, §4.3: OUT—Output to Port
    .global outb
outb:
    mov %di, %dx  # port
    mov %sil, %al # value
    outb %al, %dx
    ret

# Intel SDM Vol. 2A, §3.3: IN—Input From Port
    .global inb
inb:
    mov %di, %dx  # port
    inb %dx, %al
    ret

# Intel SDM Vol. 2B, §6.1: WRMSR—Write to Model Specific Register
    .global wrmsr
wrmsr:
    mov %edi, %ecx # MSR number
    mov %esi, %eax # low 32 bits
    mov %rsi, %rdx # high 32 bits
    shr $32, %rdx
    wrmsr
    ret

# Intel SDM Vol. 2B, §4.3: RDMSR—Read From Model Specific Register
    .global rdmsr
rdmsr:
    mov %edi, %ecx # MSR number
    rdmsr
    shl $32, %rdx # high 32 bits
    or %rdx, %rax # combine low and high
    ret
