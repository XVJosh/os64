// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 Josh <67794168+XVJosh@users.noreply.github.com>

#include "core/log.h"

static LogLevel g_min_log_level = LOG_DEBUG;

void SetLogLevel(LogLevel level)
{
    g_min_log_level = level;
}

LogLevel GetLogLevel(void)
{
    return g_min_log_level;
}

int ShouldLog(LogLevel level)
{
    return (level >= g_min_log_level);
}
