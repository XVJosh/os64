# SPDX-License-Identifier: GPL-2.0-only
# Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

# Intel SDM Vol. 2A, §3.3: LGDT/LIDT—Load Global/Interrupt Descriptor Table Register
    .global gdt_load
gdt_load:
    lgdt (%rdi)
    
    mov $0x10, %ax 
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %ss

    xor %ax, %ax
    mov %ax, %fs
    mov %ax, %gs

    leaq 1f(%rip), %rax
    pushq $0x08
    pushq %rax
    retfq
1:
    ret
