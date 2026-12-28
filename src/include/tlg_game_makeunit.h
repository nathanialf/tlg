/* src/include/tlg_game_makeunit.h: a vector made of unit length in place, the
 * zero made ahead of the quotient (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_MAKEUNIT_H
#define TLG_GAME_MAKEUNIT_H

#include "tlg_game_normalizeorzero.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: a vector made of unit length in place, zero where it is
 * shorter than 0.00001, its w kept, and the length it had. The zero is made
 * ahead of the quotient's lanes and chosen against it by address: twice in
 * FUN_007525d0 (0x7527ee and 0x752847, 0x7528b5 and 0x7528c3), twice in
 * FUN_0051f2d0 (0x51f3af and 0x51f411, 0x51f462 and 0x51f4e2), once in
 * FUN_00522400 (0x522535 and 0x5225b2) and four times in FUN_00520a70, not
 * written yet (the first at 0x520da3 and 0x520e40). In line in its callers'
 * own units: y, laid flat ahead of it, is a stored 0 in the quotient
 * (0x51f41a, 0x752850). normalizeOrZero() (tlg_game_normalizeorzero.h) makes
 * its zero last (0x75401e) */
template <class V> static inline float makeUnitLength(V &v)
{
    const float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    const bool tiny = length < 0.00001f;
    const Float4A divisor = select(Float4A(length, length, length, length), FLOAT4_ONE, tiny);
    Float4A quotient(v);
    const Float4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    quotient.x /= divisor.x;
    quotient.y /= divisor.y;
    quotient.z /= divisor.z;
    quotient.w /= divisor.w;
    const Float4A &unit = tiny ? zero : quotient;
    v = V(unit.x, unit.y, unit.z, v.w);
    return length;
}

#endif
