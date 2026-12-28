/* src/include/tlg_game_object00441e80.h: the object FUN_004422b0 feeds,
 * eight directions around it and an angle it turns toward them (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00441E80_H
#define TLG_GAME_OBJECT00441E80_H

#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: one of the eight directions around the object, 0x30
 * bytes: its weight at +0x24; the rest not traced */
struct Sector00441e80 { /* derived name */
    u8 unknown0[0x24];
    float weight; /* +0x24 */
    u8 unknown28[0x8];
};

/* derived names: the turn at +0x4 (degrees' worth, signed), the facing at
 * +0x20, eight directions from +0x30 */
struct Object00441e80 { /* derived name */
    u8 unknown0[0x4];
    float turn; /* +0x04 */
    u8 unknown8[0x18];
    Float4 facing;             /* +0x20 */
    Sector00441e80 sectors[8]; /* +0x30 */
};

/* derived name: the sector a direction lies in, one of eight around the y axis
 * by atan2 of z over x, a random one for no direction (in line in FUN_00441e80,
 * 0x441e99 to 0x441f04, and in FUN_00442000, 0x442148 to 0x4421b3) */
static inline int sectorOf(const Float4 &direction)
{
    if (direction.z == 0.0f && direction.x == 0.0f)
        return rand() & 7;
    float angle = atan2f(direction.z, direction.x);
    if (angle < 0.0f)
        angle += 6.28318548f;
    return static_cast<int>(angle * 1.27323949f + 0.5f) % 8;
}

void FUN_00441e80(Object00441e80 *self, const Float4 *direction, float amount);   /* derived name */
void FUN_0045e500(Object00441e80 *self, float x, float y, float z, float amount); /* derived name */

#endif
