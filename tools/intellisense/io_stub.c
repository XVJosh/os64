// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

// This file provides dummy implementations for IntelliSense.

#ifdef __INTELLISENSE__

#include "inc/kernel/arch/x86_64/drivers/apic/io.h"

void outb(uint16_t port, uint8_t value) {}

uint8_t inb(uint16_t port)
{
    return 0;
}

void wrmsr(uint32_t msr, uint64_t value) {}

uint64_t rdmsr(uint32_t msr)
{
    return 0;
}

#endif
