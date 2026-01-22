// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#pragma once
#include "config.h"
#include <efi.h>
#include <efilib.h>

typedef enum
{
    LOG_DEBUG,
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR
} LogLevel;

/**
 * Set the minimum log level.
 *
 * @param level LogLevel to set
 */
void SetLogLevel(LogLevel level);

/**
 * Get the current log level.
 *
 * @return Current LogLevel
 */
LogLevel GetLogLevel(void);

/**
 * Determine if a message at the given level should be logged.
 *
 * @param level LogLevel to check
 * @return Non-zero if the message should be logged, zero otherwise
 */
int ShouldLog(LogLevel level);

#define LogDebug(...) \
    if (ShouldLog(LOG_DEBUG)) \
    Print(UEFI_LOG_PREFIX L"[DEBUG] " __VA_ARGS__)
#define LogInfo(...) \
    if (ShouldLog(LOG_INFO)) \
    Print(UEFI_LOG_PREFIX L"[INFO]  " __VA_ARGS__)
#define LogWarn(...) \
    if (ShouldLog(LOG_WARN)) \
    Print(UEFI_LOG_PREFIX L"[WARN]  " __VA_ARGS__)
#define LogError(...) \
    if (ShouldLog(LOG_ERROR)) \
    Print(UEFI_LOG_PREFIX L"[ERROR] " __VA_ARGS__)

#define LogHexDebug(name, value) \
    if (ShouldLog(LOG_DEBUG)) \
    Print(UEFI_LOG_PREFIX L"[DEBUG] %s: 0x%lx\n", name, (UINT64)(value))
#define LogHexInfo(name, value) \
    if (ShouldLog(LOG_INFO)) \
    Print(UEFI_LOG_PREFIX L"[INFO]  %s: 0x%lx\n", name, (UINT64)(value))
#define LogHexWarn(name, value) \
    if (ShouldLog(LOG_WARN)) \
    Print(UEFI_LOG_PREFIX L"[WARN]  %s: 0x%lx\n", name, (UINT64)(value))
#define LogHexError(name, value) \
    if (ShouldLog(LOG_ERROR)) \
    Print(UEFI_LOG_PREFIX L"[ERROR] %s: 0x%lx\n", name, (UINT64)(value))
