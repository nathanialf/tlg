#ifndef TLG_GAME_WALLINFLSPACE_H
#define TLG_GAME_WALLINFLSPACE_H

#include "tlg_math.h"

/* derived names: the space beside the way that a wall takes, by side (the
 * path generator's list at +0x3578 and the one at +0x36e0, read by
 * FUN_003d6020). 0x80 bytes (the list's stride, 0x3d6467). */
struct WallInflSpace003d6020 { /* derived name */

    /* whether the wall is on a side, on any with a negative one (0x3d6300 to
     * 0x3d6322: the bit's test, 0x3d6316, ahead of the other, 0x3d631a) */
    int isOnSide(int side) const /* derived name */
    {
        return side >= 0 ? sides & (1 << side) : sides != 0;
    }

    int sides; /* +0x0: a bit for each side */
    u8 unknown4[0x2c];
    float distances[2]; /* +0x30: by side */
    u8 unknown38[0x8];
    Float4A position; /* +0x40 */
    Float4A normal;   /* +0x50 */
    u8 unknown60[0x18];
    int unknown78; /* +0x78: with 2 the wall can turn a gaze (0x3d5c64) */
    u8 unknown7c[0x4];
};

#endif
