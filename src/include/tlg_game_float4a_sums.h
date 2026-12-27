/* src/include/tlg_game_float4a_sums.h: the sum of two Float4A and a Float4A scaled, x, y and z worked and w the
 * left operand's (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FLOAT4A_SUMS_H
#define TLG_GAME_FLOAT4A_SUMS_H

#include "tlg_math.h"

/* derived names: the operators tlg_game_direction.h and tlg_game_curve00517a50.h share. The sum takes its right
 * operand by value: it is read before the left one, which leaves the left one first in the addition (0x43f9ee,
 * 0x43fa1e: +0x2a0 loaded, +0x2b0 added; 0x13ce52f, 0x13ce549) */
static inline Float4A operator+(const Float4A &a, Float4A b)
{
    return Float4A(a.x + b.x, a.y + b.y, a.z + b.z, a.w);
}

static inline Float4A operator*(const Float4A &a, float scale)
{
    return Float4A(a.x * scale, a.y * scale, a.z * scale, a.w);
}

#endif
