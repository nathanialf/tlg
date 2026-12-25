/* src/include/tlg_game_record009fa810.h: the records FUN_009fa810 appends
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD009FA810_H
#define TLG_GAME_RECORD009FA810_H

#include "tlg_game_array.h"
#include "tlg_game_float2.h"

/* derived names: the two pointers a record starts with (copied as one
 * 16-byte block: `vmovups xmm0, [rbx]` at 0x9fa8dc) */
struct Pair009fa810 { /* derived name */
    void *first;      /* +0x0 */
    void *second;     /* +0x8 */
};

/* derived names: a projectile attached to a triangle of a skin mesh, 32 bytes:
 * the two components, the triangle's index, a point of it and a byte (what
 * FUN_00a156b0 fills), copied member by member in its copy constructor's order
 * (FUN_009fa810: +0x10 first, then the pair, then +0x14, +0x18, +0x1c each on
 * its own). The point is two floats: its script reader stores it by `vmovss`
 * (0xc8d9d5, 0xc8dbed) */
struct Record009fa810 { /* derived name */

    /* the pair cleared; the byte is each user's own last store (0xa15972,
     * 0xa15f55). Defined beside FUN_009fa810 (leaf_009fa810.cpp). INFERRED
     * from its two users: each stores both pointers right behind the clear
     * and still holds it (0xa1593a the first half, 0xa15f11 the whole), so
     * neither user's file saw the body, and the link puts it in line */
    Record009fa810();

    Record009fa810(const Record009fa810 &o)
    {
        triangle = o.triangle;
        pair = o.pair;
        point = o.point;
        unknown1c = o.unknown1c;
    }

    Pair009fa810 pair; /* +0x0 */
    int triangle;      /* +0x10 */
    Float2 point;      /* +0x14 */
    u8 unknown1c;      /* +0x1c */
};

#endif
