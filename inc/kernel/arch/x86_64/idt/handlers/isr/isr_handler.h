// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once

static const char* isr_messages[] = {
    [0]  = "Divide Error",
    [1]  = "Debug Exception",
    [2]  = "NMI Interrupt",
    [3]  = "Breakpoint",
    [4]  = "Overflow",
    [5]  = "BOUND Range Exceeded",
    [6]  = "Invalid Opcode",
    [7]  = "Device Not Available",
    [8]  = "Double Fault",
    [9]  = "Coprocessor Segment Overrun",
    [10] = "Invalid TSS",
    [11] = "Segment Not Present",
    [12] = "Stack-Segment Fault",
    [13] = "General Protection",
    [14] = "Page Fault",
    [15] = "Intel Reserved",
    [16] = "x87 FPU Floating-Point Error",
    [17] = "Alignment Check",
    [18] = "Machine Check",
    [19] = "SIMD Floating-Point Exception",
    [20] = "Virtualization Exception",
    [21] = "Control Protection Exception",
    [22] = "Intel Reserved",
    [23] = "Intel Reserved",
    [24] = "Intel Reserved",
    [25] = "Intel Reserved",
    [26] = "Intel Reserved",
    [27] = "Intel Reserved",
    [28] = "Intel Reserved",
    [29] = "Intel Reserved",
    [30] = "Intel Reserved",
    [31] = "Intel Reserved"
};
