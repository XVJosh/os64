# SPDX-License-Identifier: GPL-2.0-only
# Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

# ISR (CPU does not push error code)
.macro ISR_NOERR n
    .global isr\n
isr\n:
    pushq $0  # fake error code
    pushq $\n # vector
    jmp isr_common_stub
.endm

# ISR (CPU pushes error code)
.macro ISR_ERR n
    .global isr\n
isr\n:
    pushq $\n # vector
    jmp isr_common_stub
.endm

# IRQ (CPU does not push error code)
.macro IRQ n
    .global irq\n
irq\n:
    pushq $0       # fake error code
    pushq $(\n+32) # vector (aligned with IDT entry)
    jmp irq_common_stub
.endm

# Push all general purpose registers
.macro PUSH_REGS
    pushq %rax
    pushq %rbx
    pushq %rcx
    pushq %rdx
    pushq %rbp
    pushq %rsi
    pushq %rdi
    pushq %r8
    pushq %r9
    pushq %r10
    pushq %r11
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
.endm

# Pop all general purpose registers
.macro POP_REGS
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %r11
    popq %r10
    popq %r9
    popq %r8
    popq %rdi
    popq %rsi
    popq %rbp
    popq %rdx
    popq %rcx
    popq %rbx
    popq %rax
.endm
