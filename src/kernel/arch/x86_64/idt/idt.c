// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "arch/x86_64/idt/idt.h"
#include "arch/x86_64/idt/handlers/irq/irq.h"
#include "arch/x86_64/idt/handlers/isr/isr.h"

/**
 * IDT entry structure.
 *
 * @note Intel SDM Vol. 3A, §7.14.1: 64-Bit Mode IDT
 */
typedef struct
{
    uint16_t offset_0_15;
    uint16_t selector;
    uint8_t ist;
    uint8_t access;
    uint16_t offset_16_31;
    uint32_t offset_32_63;
    uint32_t reserved;
} __attribute__((packed)) IDTEntry;

/**
 * IDT pointer structure.
 *
 * @note Intel SDM Vol. 3A, §2.4: Memory Management Registers
 * @note Intel SDM Vol. 3A, §2.4.3: IDTR Interrupt Descriptor Table Register
 */
typedef struct
{
    uint16_t limit;
    uint64_t base;
} __attribute__((packed)) IDTPointer;

/**
 * Load the IDT into the CPU using the LIDT instruction.
 *
 * @note idt_load.S
 */
extern void idt_load(IDTPointer*);

static IDTEntry idt[256];
static IDTPointer idt_ptr;

/**
 * Create an IDT entry.
 *
 * @param offset The 64-bit address of the interrupt handler.
 * @param selector The code segment selector from GDT.
 * @param ist The 3-bit interrupt stack table index (0 = no stack switch).
 * @param access The type and attributes byte (P, DPL, gate type bits).
 * @return The created IDT entry.
 *
 * @note Intel SDM Vol. 3A, §7.14.1: 64-Bit Mode IDT
 */
static IDTEntry make_entry(uint64_t offset, uint16_t selector, uint8_t ist, uint8_t access)
{
    IDTEntry e = {0};
    e.offset_0_15 = offset & 0xFFFF;
    e.selector = selector;
    e.ist = ist & 0x07;
    e.access = access;
    e.offset_16_31 = (offset >> 16) & 0xFFFF;
    e.offset_32_63 = (offset >> 32) & 0xFFFFFFFF;
    e.reserved = 0;
    return e;
}

void idt_init(void)
{
    // clang-format off
    void* entry_table[48] =
    {
        isr0,  isr1,  isr2,  isr3,  isr4,  isr5,  isr6,  isr7,
        isr8,  isr9,  isr10, isr11, isr12, isr13, isr14, isr15,
        isr16, isr17, isr18, isr19, isr20, isr21, isr22, isr23,
        isr24, isr25, isr26, isr27, isr28, isr29, isr30, isr31,
        irq0,  irq1,  irq2,  irq3,  irq4,  irq5,  irq6,  irq7,
        irq8,  irq9,  irq10, irq11, irq12, irq13, irq14, irq15
    };
    // clang-format on

    // Fill IDT entries
    for (int i = 0; i < (int)(sizeof(entry_table) / sizeof(void*)); i++)
    {
        idt[i] = make_entry((uint64_t)entry_table[i], 0x08, 0, 0x8E);
    }

    // Fill IDTR
    idt_ptr.limit = sizeof(idt) - 1;
    idt_ptr.base = (uint64_t)&idt;

    // Load IDT into CPU
    idt_load(&idt_ptr);
}
