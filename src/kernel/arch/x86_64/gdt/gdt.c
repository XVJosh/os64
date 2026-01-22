// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "arch/x86_64/gdt/gdt.h"

/**
 * GDT entry structure.
 *
 * @note Intel SDM Vol. 3A, §3.4.5: Segment Descriptors
 */
typedef struct
{
    uint16_t limit_0_15;
    uint16_t base_0_15;
    uint8_t base_16_23;
    uint8_t access;
    uint8_t flags;
    uint8_t base_24_31;
} __attribute__((packed)) GDTEntry;

/**
 * GDT TSS entry structure.
 *
 * @note Intel SDM Vol. 3A, §9.2.3: TSS Descriptor in 64-bit mode
 */
typedef struct
{
    uint16_t limit_0_15;
    uint16_t base_0_15;
    uint8_t base_16_23;
    uint8_t access;
    uint8_t flags;
    uint8_t base_24_31;
    uint32_t base_32_63;
    uint32_t reserved;
} __attribute__((packed)) GDTTSS;

/**
 * GDT pointer structure.
 *
 * @note Intel SDM Vol. 3A, §2.4: Memory Management Registers
 * @note Intel SDM Vol. 3A, §2.4.1: Global Descriptor Table Register (GDTR)
 */
typedef struct
{
    uint16_t limit;
    uint64_t base;
} __attribute__((packed)) GDTPtr;

/**
 * Load the GDT into the CPU using the LGDT instruction.
 *
 * @note gdt_load.S
 */
extern void gdt_load(GDTPtr*);

static GDTEntry gdt[5];
static GDTPtr gdt_ptr;

/**
 * Create a GDT entry.
 *
 * @param base The base address of the segment (ignored in 64-bit mode).
 * @param limit The 20-bit segment limit (granularity depends on G flag in flags).
 * @param access The access byte (P, DPL, S, Type bits).
 * @param flags The upper nibble (G, DB, L, AVL bits).
 * @return The created GDT entry.
 *
 * @note Intel SDM Vol. 3A, §3.4.5: Segment Descriptors
 */
static GDTEntry make_entry(uint32_t base, uint32_t limit, uint8_t access, uint8_t flags)
{
    GDTEntry e;
    e.limit_0_15 = limit & 0xFFFF;
    e.base_0_15 = base & 0xFFFF;
    e.base_16_23 = (base >> 16) & 0xFF;
    e.access = access;
    e.flags = ((limit >> 16) & 0xF) | ((flags & 0xF) << 4);
    e.base_24_31 = (base >> 24) & 0xFF;
    return e;
}

void gdt_init(void)
{
    // TODO: Set up and load a TSS for kernel stack switching.

    // Fill GDT entries
    gdt[0] = make_entry(0, 0, 0, 0);            // Null descriptor
    gdt[1] = make_entry(0, 0xFFFFF, 0x9A, 0xA); // Kernel code segment (64-bit)
    gdt[2] = make_entry(0, 0xFFFFF, 0x92, 0xC); // Kernel data segment
    gdt[3] = make_entry(0, 0xFFFFF, 0xFA, 0xA); // User code segment (64-bit)
    gdt[4] = make_entry(0, 0xFFFFF, 0xF2, 0xC); // User data segment

    // Fill GDTR
    gdt_ptr.limit = sizeof(gdt) - 1;
    gdt_ptr.base = (uint64_t)&gdt;

    // Load GDT into CPU
    gdt_load(&gdt_ptr);
}
