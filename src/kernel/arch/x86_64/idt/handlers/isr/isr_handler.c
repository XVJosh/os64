// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "arch/x86_64/idt/handlers/isr/isr_handler.h"
#include "arch/x86_64/idt/handlers/trapframe.h"
#include "core/ostream.h"
#include <stdint.h>

void isr_handler_c(Trapframe* r)
{
    kprint("==============================\n");
    kprintf("%s\n", isr_messages[r->trapno]);
    kprint("==============================\n");
    kprintf("Error Code:  0x%x\n", r->err);
    kprintf("Trap Number: %u\n", r->trapno);
    kprint("==============================\n");
    kprintf("SS:     0x%x\n", r->ss);
    kprintf("RSP:    0x%x\n", (void*)r->rsp);
    kprintf("RFLAGS: 0x%x\n", (void*)r->rflags);
    kprintf("CS:     0x%x\n", r->cs);
    kprintf("RIP:    0x%x\n", (void*)r->rip);
    kprint("==============================\n");
    kprintf("RAX: 0x%x\n", (void*)r->rax);
    kprintf("RBX: 0x%x\n", (void*)r->rbx);
    kprintf("RCX: 0x%x\n", (void*)r->rcx);
    kprintf("RDX: 0x%x\n", (void*)r->rdx);
    kprintf("RBP: 0x%x\n", (void*)r->rbp);
    kprintf("RSI: 0x%x\n", (void*)r->rsi);
    kprintf("RDI: 0x%x\n", (void*)r->rdi);
    kprint("==============================\n");
    kprintf("R8:  0x%x\n", (void*)r->r8);
    kprintf("R9:  0x%x\n", (void*)r->r9);
    kprintf("R10: 0x%x\n", (void*)r->r10);
    kprintf("R11: 0x%x\n", (void*)r->r11);
    kprintf("R12: 0x%x\n", (void*)r->r12);
    kprintf("R13: 0x%x\n", (void*)r->r13);
    kprintf("R14: 0x%x\n", (void*)r->r14);
    kprintf("R15: 0x%x\n", (void*)r->r15);
    kprint("==============================\n");

    for (;;)
    {
        // Halt CPU
        asm volatile("hlt");
    }
}
