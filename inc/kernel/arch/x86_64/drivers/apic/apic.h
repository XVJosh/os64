// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include <stdint.h>

/**
 * Initialize the Local APIC for handling interrupts.
 */
void apic_init(void);

/**
 * Send an End-Of-Interrupt (EOI) signal to the Local APIC.
 */
void apic_send_eoi(void);

/**
 * Disable the legacy Programmable Interrupt Controller (PIC).
 */
void pic_disable(void);
