# SPDX-License-Identifier: GPL-2.0-only
# Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "../macros.S"

# https://wiki.osdev.org/Interrupts#General_IBM-PC_Compatible_Interrupt_Information

IRQ 0  # Programmable Interrupt Timer Interrupt
IRQ 1  # Keyboard Interrupt
IRQ 2  # Cascade
IRQ 3  # COM2
IRQ 4  # COM1
IRQ 5  # LPT2
IRQ 6  # Floppy Disk
IRQ 7  # LPT1
IRQ 8  # CMOS Real-Time Clock
IRQ 9  # Free for peripherals / legacy SCSI / NIC
IRQ 10 # Free for peripherals / SCSI / NIC
IRQ 11 # Free for peripherals / SCSI / NIC
IRQ 12 # PS2 Mouse
IRQ 13 # FPU / Coprocessor / Inter-processor
IRQ 14 # Primary ATA Hard Disk
IRQ 15 # Secondary ATA Hard Disk

    .global irq_common_stub
    .extern irq_handler_c
irq_common_stub:
    PUSH_REGS
    mov %rsp, %rdi
    call irq_handler_c
    POP_REGS
    add $16, %rsp # pop vector + error code
    iretq # return from interrupt
