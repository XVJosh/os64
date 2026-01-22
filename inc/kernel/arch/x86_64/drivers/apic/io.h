// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include <stdint.h>

/**
 * Write a byte to a specified port.
 * 
 * @param port The port to write to.
 * @param value The byte value to write.
 */
extern void outb(uint16_t port, uint8_t value);

/**
 * Read a byte from a specified port.
 * 
 * @param port The port to read from.
 * @return The byte read from the port.
 */
extern uint8_t inb(uint16_t port);

/**
 * Write a value to a Model-Specific Register (MSR).
 * 
 * @param msr The MSR to write to.
 * @param value The value to write.
 */
extern void wrmsr(uint32_t msr, uint64_t value);

/**
 * Read a value from a Model-Specific Register (MSR).
 * 
 * @param msr The MSR to read from.
 * @return The value read from the MSR.
 */
extern uint64_t rdmsr(uint32_t msr);
