# SPDX-License-Identifier: GPL-2.0-only
# Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "../macros.S"

# Intel SDM Vol. 3A, §7.3.1: External Interrupts

ISR_NOERR 0  # Divide Error
ISR_NOERR 1  # Debug Exception
ISR_NOERR 2  # NMI Interrupt
ISR_NOERR 3  # Breakpoint
ISR_NOERR 4  # Overflow
ISR_NOERR 5  # BOUND Range Exceeded
ISR_NOERR 6  # Invalid Opcode (Undefined Opcode)
ISR_NOERR 7  # Device Not Available (No Math Coprocessor)
ISR_ERR   8  # Double Fault
ISR_NOERR 9  # Coprocessor Segment Overrun (reserved)
ISR_ERR   10 # Invalid TSS
ISR_ERR   11 # Segment Not Present
ISR_ERR   12 # Stack-Segment Fault
ISR_ERR   13 # General Protection
ISR_ERR   14 # Page Fault
ISR_NOERR 15 # Intel Reserved
ISR_NOERR 16 # x87 FPU Floating-Point Error (Math Fault)
ISR_ERR   17 # Alignment Check
ISR_NOERR 18 # Machine Check
ISR_NOERR 19 # SIMD Floating-Point Exception
ISR_NOERR 20 # Virtualization Exception
ISR_ERR   21 # Control Protection Exception
ISR_NOERR 22 # Intel Reserved
ISR_NOERR 23 # Intel Reserved
ISR_NOERR 24 # Intel Reserved
ISR_NOERR 25 # Intel Reserved
ISR_NOERR 26 # Intel Reserved
ISR_NOERR 27 # Intel Reserved
ISR_ERR   28 # Intel Reserved
ISR_ERR   29 # Intel Reserved
ISR_NOERR 30 # Intel Reserved
ISR_NOERR 31 # Intel Reserved

    .global isr_common_stub
    .extern isr_handler_c
isr_common_stub:
    PUSH_REGS
    mov %rsp, %rdi
    call isr_handler_c
    POP_REGS
    add $16, %rsp # pop vector + error code
    iretq # return from interrupt
