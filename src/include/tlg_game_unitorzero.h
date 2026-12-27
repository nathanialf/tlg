#ifndef TLG_GAME_UNITORZERO_H
#define TLG_GAME_UNITORZERO_H

#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived name: a vector made of unit length, lane by lane, zero where it is
 * shorter than 0.00001: the divisor is the constant ones or the length spread
 * over four lanes, read through the address chosen (0x29e703, 0x29e70b), and
 * so is the answer. The answer is of the aligned type: its x and y are one
 * quadword, whole in FUN_0029e940 (0x2a06b0) and here read as its two halves
 * (0x29e73d, 0x29e741), z on its own behind them (0x29e746, 0x2a06b3); the
 * zero stands below the quotient in the frame (0x29e738). FUN_00a73680 has the
 * same two choices by address (0xa73e0e, 0xa73e2e) */
static inline Float4A unitOrZero(const Float4A &v)
{
    const float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    const bool tiny = length < 0.00001f;
    const Float4A lengths(length, length, length, length);
    const Float4Data &divisor = tiny ? FLOAT4_ONE : static_cast<const Float4Data &>(lengths);
    const Float4A quotient(v.x / divisor.x, v.y / divisor.y, v.z / divisor.z, v.w / divisor.w);
    const Float4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    const Float4A &unit = tiny ? zero : quotient;
    return Float4A(unit.x, unit.y, unit.z, v.w);
}

#endif
