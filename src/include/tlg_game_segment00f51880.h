/* src/include/tlg_game_segment00f51880.h: what the six copies of
 * FUN_00f51880 (the nearest point of a segment, one copy per unit: 0xf51880,
 * 0xf85810, 0xf91360, 0x1002940, 0x1212f60, 0x126de60) are written with
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_SEGMENT00F51880_H
#define TLG_GAME_SEGMENT00F51880_H

#include "tlg_game_clamp.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: a direction scaled in place, the factor by reference: the
 * base keeps the clamp's choice of an address and reads the factor through
 * it afterwards (`cmovbe rcx, rdx; vmovss xmm0, [rcx]` at 0xf5194b); a
 * factor passed by value is folded into a minimum and a mask */
inline void scaleBy(Float4A &v, const float &factor)
{
    v.x *= factor;
    v.y *= factor;
    v.z *= factor;
}

/* derived name: a point moved by a direction, its fourth word kept (read as
 * an int, `mov ecx, [rsi+0xc]` at 0xf51953) */
inline Float4A movedBy(const Float4A &point, const Float4A &v)
{
    return Float4A(point.x + v.x, point.y + v.y, point.z + v.z, point.w);
}

/* derived name: puts a point on another and returns how far it moved */
inline float moveTo(Float4A &point, const Float4A &to)
{
    const float x = point.x - to.x;
    const float y = point.y - to.y;
    const float z = point.z - to.z;
    point = to;
    return sqrtf(x * x + y * y + z * z);
}

#endif
