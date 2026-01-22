# SPDX-License-Identifier: GPL-2.0-only
# Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

# Intel SDM Vol. 2A, §3.3: LGDT/LIDT—Load Global/Interrupt Descriptor Table Register
    .global idt_load
idt_load:
    lidt (%rdi)
    ret
