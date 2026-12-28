/* src/include/tlg_game_moved.h: a point moved by an offset, taken in line by two units. */
#ifndef TLG_GAME_MOVED_H
#define TLG_GAME_MOVED_H

#include "tlg_math.h"

/* derived name: a point moved by an offset, its fourth word kept: the place of a
 * node in FUN_0081a140 (0x81a41f to 0x81a437, leaf_008192d0.cpp) and the two
 * ends of the clipped line in FUN_00a66ab0 (leaf_00a66790.cpp) */
static inline Float4A moved(const Float4A &point, const Float4A &offset)
{
    return Float4A(offset.x + point.x, offset.y + point.y, offset.z + point.z, point.w);
}

#endif
