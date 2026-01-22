// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "arch/x86_64/drivers/apic/apic.h"
#include "arch/x86_64/idt/handlers/trapframe.h"
#include "core/ostream.h"
#include <stdint.h>

void irq_handler_c(Trapframe* r)
{
    // TODO: print more detailed info about the interrupt
    kprintf("Interrupt occurred: code %u\n", r->trapno);

    // Send EOI to APIC so we can receive more interrupts
    apic_send_eoi();

    // TODO: dispatch to specific device drivers based on r->trapno
}
