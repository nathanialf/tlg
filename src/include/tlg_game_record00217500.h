/* src/include/tlg_game_record00217500.h: the 0xf0-byte record FUN_00217500
 * appends (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD00217500_H
#define TLG_GAME_RECORD00217500_H

#include "tlg_game_array.h"
#include "tlg_simd.h"

/* derived names: a vector that copies itself through its own constructor
 * (one `vmovaps` load and store), so that a class holding it copies it on
 * its own and not inside a block with its neighbours (leaf_01063ac0.cpp's
 * form) */
struct Vector00217500 { /* derived name */

    Vector00217500() {}

    /* set lane by lane: the box's two constants are eight float stores,
     * which the stores merge into one 32-byte store (0xa0003f) */
    void set(float x, float y, float z, float w)
    {
        lane(quad, 0) = x;
        lane(quad, 1) = y;
        lane(quad, 2) = z;
        lane(quad, 3) = w;
    }

    Vector00217500(const Vector00217500 &other) : quad(other.quad) {}

    Vec4 quad;
};

/* derived names: two floats and an int FUN_00a00010 and FUN_002155f0 fill,
 * and an int the record's constructor clears; the record's copy moves the
 * four words as one aligned vector (`vmovaps` at 0x2175c6, between the
 * vectors' own copies), so the words share their storage with a vector */
struct Key00217500 { /* derived name */

    union {
        Vec4 quad; /* the four words copied whole */

        struct {
            float unknown0; /* +0x0 */
            float unknown4; /* +0x4 */
            int unknown8;   /* +0x8 */
            int unknownc;   /* +0xc */
        };
    };
};

/* derived names: the element of an array appended to by FUN_002155f0, FUN_008302e0, FUN_00a00010 and FUN_013325c0:
 * six vectors each copied by its own aligned move, an int, three more such vectors, a vector and an int copied together (the int first), two more vectors and an 8-byte word; the fields are not traced */
struct Record00217500 { /* derived name */

    /* the box at +0xc0 made empty (1e9 and -1e9 with w 1, one 32-byte
     * store), then the ints at +0x3c, +0x60 and +0xb0 cleared, in that
     * order (FUN_00a00010 at 0xa0003f, FUN_002155f0 at 0x215959); the rest
     * is left to the caller */
    Record00217500()
    {
        unknownc0.set(1e9f, 1e9f, 1e9f, 1.0f);
        unknownd0.set(-1e9f, -1e9f, -1e9f, 1.0f);
        unknown30.unknownc = 0;
        unknown60 = 0;
        unknownb0 = 0;
    }

    Vector00217500 unknown0;  /* +0x0 */
    Vector00217500 unknown10; /* +0x10 */
    Vector00217500 unknown20; /* +0x20 */
    Key00217500 unknown30;    /* +0x30 */
    Vector00217500 unknown40; /* +0x40 */
    Vector00217500 unknown50; /* +0x50 */
    int unknown60;            /* +0x60 */
    Vector00217500 unknown70; /* +0x70 */
    Vector00217500 unknown80; /* +0x80 */
    Vector00217500 unknown90; /* +0x90 */
    Vec4 unknowna0;           /* +0xa0 */
    int unknownb0;            /* +0xb0 */
    Vector00217500 unknownc0; /* +0xc0: a box's minimum (derived name) */
    Vector00217500 unknownd0; /* +0xd0: its maximum (derived name) */
    void *unknowne0;          /* +0xe0 */
};

/* the append is FUN_00217500, out of line (leaf_00217500.cpp): FUN_002155f0,
 * FUN_008302e0, FUN_00a00010 and FUN_013325c0 call it */
extern template void Array05943280<Record00217500>::push(const Record00217500 &);

#endif
