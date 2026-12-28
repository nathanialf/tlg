#ifndef TLG_GAME_POINT_BETWEEN_H
#define TLG_GAME_POINT_BETWEEN_H

#include "tlg_game_curve00517a50.h"
#include "tlg_game_float4a_sums.h"

/* derived name: the point `t` of the way from one point to another, w the first one's
 * (FUN_00a78120 at 0xa783b1 to 0xa7841f, FUN_003e5440 at 0x3e572e to 0x3e57ab) */
static inline Float4A pointBetween(const Float4A &from, const Float4A &to,
                                   float t) /* derived name */
{
    return from + (to - from) * t;
}

#endif
