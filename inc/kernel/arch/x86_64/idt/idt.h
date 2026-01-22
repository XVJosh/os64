// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include <stdint.h>

/**
 * Initialize the Interrupt Descriptor Table (IDT) with standard ISR and IRQ stubs.
 */
void idt_init(void);
