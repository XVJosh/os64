// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "arch/x86_64/drivers/apic/apic.h"
#include "arch/x86_64/gdt/gdt.h"
#include "arch/x86_64/idt/idt.h"
#include "bootinfo.h"
#include "core/ostream.h"
#include "drivers/video/console.h"
#include "drivers/video/framebuffer.h"
#include <stdint.h>

BootInfo* g_boot_info;

void kmain(BootInfo* bootinfo)
{
    if (!bootinfo) // Cannot proceed without bootinfo
    {
        for (;;)
        {
            // Halt CPU
            asm volatile("hlt");
        }
    }

    g_boot_info = bootinfo;

    fb_init();
    con_init();
    ostream_init(); // Initialize output stream after console

    fb_clear_screen(0x000000); // Clear to black

    gdt_init();
    kprint("GDT initialized.\n");

    idt_init();
    kprint("IDT initialized.\n");

    apic_init();
    kprint("APIC initialized.\n");

    // TODO: Implement PMM

    // Test divide by zero exception
    // volatile int zero = 0;
    // volatile int ten = 10;
    // volatile int divide_by_zero = ten / zero; // This should trigger a divide by zero exception
    // (void)divide_by_zero;                     // suppress unused variable warning

    kprint("No further actions. Halting CPU...\n");

    for (;;)
    {
        // Halt CPU
        asm volatile("hlt");
    }
}
