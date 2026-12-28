/* src/include/tlg_game_triple00d0da20.h: three floats kept in an array
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TRIPLE00D0DA20_H
#define TLG_GAME_TRIPLE00D0DA20_H

#include "tlg_math.h"

/* derived names: three 4-byte values copied one by one (FUN_013cb600
 * clears a local of it, the first by a 4-byte store and the other two by
 * one 8-byte store, has FUN_00c8e050 fill it and appends it at 0x13cb90e);
 * the block aligned 4. Compared as floats, x, y, then z (FUN_013b4990's
 * searches: `vucomiss xmm0, [rdi]; jne`, then +4 and +8), and assigned one
 * field at a time (its case 0: three 4-byte moves, where a whole copy of
 * the 12 bytes would be one 8-byte and one 4-byte move). Its copy
 * constructor is not written out: a list of them is copied as bytes
 * (FUN_00cfa640, 0xcfa6e8 to 0xcfa6fa), and an append assigns
 * (FUN_00d0da20, 0xd0dabc to 0xd0dad2) */
struct Triple00d0da20 { /* derived name */
    float x;            /* +0x0 */
    float y;            /* +0x4 */
    float z;            /* +0x8 */

    Triple00d0da20() {}

    Triple00d0da20(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    Triple00d0da20 &operator=(const Triple00d0da20 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }

    bool operator==(const Triple00d0da20 &o) const
    {
        return x == o.x && y == o.y && z == o.z;
    }
};

/* derived name: the four floats made of a triple and a fourth, the three
 * copied one by one (FUN_01354b10: the lanes go from the saved point to the
 * list's point as integers, `mov [rax+0x30], r14d`, the fourth a constant).
 * The engine's four-float constructor from three; it stands here because
 * tlg_math.h does not know the triple. */
inline Float4 withW(const Triple00d0da20 &v, float w) /* derived name */
{
    return Float4(v.x, v.y, v.z, w);
}

#endif
