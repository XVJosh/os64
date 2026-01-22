// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "arch/x86_64/drivers/apic/apic.h"
#include "arch/x86_64/drivers/apic/io.h"

// PIC ports
#define PIC1_COMMAND 0x20
#define PIC1_DATA 0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA 0xA1

// MSR for Local APIC base address
#define IA32_APIC_BASE_MSR 0x1B
#define APIC_BASE_ENABLE (1 << 11)

// Local APIC register offsets
#define APIC_REG_ID 0x0020
#define APIC_REG_EOI 0x00B0
#define APIC_REG_SPURIOUS 0x00F0
#define APIC_REG_TPR 0x0080

static volatile uint32_t* apic_base = 0;

// Write to Local APIC register
static inline void apic_write(uint32_t reg, uint32_t value)
{
    apic_base[reg / 4] = value;
}

// Read from Local APIC register
static inline uint32_t apic_read(uint32_t reg)
{
    return apic_base[reg / 4];
}

void pic_disable(void)
{
    // Mask all interrupts on both PICs
    outb(PIC1_DATA, 0xFF);
    outb(PIC2_DATA, 0xFF);
}

void apic_init(void)
{
    // Disable the legacy PIC first
    pic_disable();

    // Get the Local APIC base address from MSR
    uint64_t apic_msr = rdmsr(IA32_APIC_BASE_MSR);

    // Enable the Local APIC if it's not already enabled
    if (!(apic_msr & APIC_BASE_ENABLE))
    {
        apic_msr |= APIC_BASE_ENABLE;
        wrmsr(IA32_APIC_BASE_MSR, apic_msr);
    }

    // Extract the base address (bits 12-35, page aligned)
    apic_base = (volatile uint32_t*)(apic_msr & 0xFFFFF000);

    // Enable the Local APIC by setting spurious interrupt vector
    // Bit 8 = Software Enable
    // Vector 0xFF = Spurious interrupt vector (can be anything 0x10-0xFF)
    apic_write(APIC_REG_SPURIOUS, 0x1FF);

    // Set Task Priority to 0 (accept all interrupts)
    apic_write(APIC_REG_TPR, 0);
}

void apic_send_eoi(void)
{
    // Write 0 to the EOI register to signal end of interrupt
    apic_write(APIC_REG_EOI, 0);
}
