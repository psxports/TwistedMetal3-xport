#ifndef SUPPORT_H
#define SUPPORT_H

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#include "psx.h"

static inline sint32 abs32(sint32 value)
{
    return (sint32)(value < 0 ? 0u - (uint32)value : (uint32)value);
}

static inline sint16 abs16(sint32 value)
{
    return (sint16)abs32((sint16)value);
}

__declspec(noreturn) void game_fail(const char *operation);

#endif
