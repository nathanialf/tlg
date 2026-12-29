/* src/include/tlg_game_record0140c1c0.h: the 0x2d0-byte record FUN_010c67c0
 * builds three of in a row, its constructor FUN_0140c1c0 out of line in
 * func_010d4060.cpp (the unit whose VECTOR_W, VECTOR_Y and VECTOR_X it copies; game
 * region; docs/TARGETS.md). Every name here is derived: the fields are read
 * from the constructor's stores only, their uses are not traced. */
#ifndef TLG_GAME_RECORD0140C1C0_H
#define TLG_GAME_RECORD0140C1C0_H

#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_frame.h"
#include "tlg_game_object016c1280.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

struct GripOwner010d2370;

/* derived names: the four slots' vectors, 0x84 bytes cleared by a
 * constructor of their own: the record's constructor holds them as one
 * block move in the members' order, before the vector at +0x2a0 is stored
 * (0x140c41f to 0x140c44d), where stores of the record's own constructor
 * are gathered after it, at the first read that follows (MemCpyOptimizer.cpp
 * tryMergingIntoMemset: the block is made where the scan stops) */
struct Slots0140c1c0 { /* derived name */

    Slots0140c1c0() : unknown80(0) {}

    Vector4 unknown0[4];  /* +0x0: zero */
    Vector4 unknown40[4]; /* +0x40: zero, then VECTOR_X lane by lane */
    int unknown80;        /* +0x80 */
};

struct Record0140c1c0 { /* derived name */

    /* FUN_0140c1c0: the members, then the five arrays made four long, the
     * 25 words and the five pointers cleared, the four slots emptied */
    Record0140c1c0();

    /* derived name: the two axes FUN_010d2680 hands on for one of its three tries, the
     * angle at +0x2b0 less five degrees from the rotation's x axis (0x10d38b2) */
    void FUN_010d3880(unsigned index, Float4A &forward, Float4A &side, const Float4A &normal,
                      const Float4A &rotation) const;

    const GripOwner010d2370 *unknown0;          /* +0x0: null */
    int unknown8;                               /* +0x8: -1 */
    Array01343a80<u32> values10;                /* +0x10: four */
    int unknown28;                              /* +0x28 */
    int unknown2c[5][5];                        /* +0x2c: cleared again by the body */
    int unknown90;                              /* +0x90 */
    Frame016c1128 framea0;                      /* +0xa0 */
    Array01343a80<Frame016c1128> framesc0;      /* +0xc0: four */
    const Frame016c1128 *framed8;               /* +0xd8: not stored; read (0x10cf692) */
    u8 unknowne0[4];                            /* +0xe0: not stored */
    int unknowne4;                              /* +0xe4 */
    int unknowne8;                              /* +0xe8 */
    void *unknownf0[5];                         /* +0xf0: 0x28 bytes cleared, widths not traced */
    Vec4 unknown120;                            /* +0x120: zero */
    Float4A unknown130;                         /* +0x130: VECTOR_Y, lane by lane */
    Vec4 unknown140;                            /* +0x140: zero */
    Float4A unknown150;                         /* +0x150: VECTOR_Y, lane by lane */
    u8 unknown160[4];                           /* +0x160: not stored */
    float unknown164;                           /* +0x164: not stored; read (0x10cf866) */
    u8 unknown168[8];                           /* +0x168: not stored */
    float unknown170;                           /* +0x170: its store not merged with the next two */
    int unknown174;                             /* +0x174 */
    int unknown178;                             /* +0x178 */
    Float4A unknown180;                         /* +0x180: VECTOR_W, lane by lane */
    Float4A unknown190;                         /* +0x190: the one before, lane by lane */
    Array01343a80<Frame016c1128> frames1a0;     /* +0x1a0: four */
    Array01343a80<UnitVector013fa9b0> units1b8; /* +0x1b8: four */
    Array01343a80<u32> values1d0;               /* +0x1d0: four */
    void *unknown1e8[5];    /* +0x1e8: cleared by the body with the words at +0x2c */
    Slots0140c1c0 slots210; /* +0x210 */
    Vec4 unknown2a0;        /* +0x2a0: zero */
    float unknown2b0[4];    /* +0x2b0: angles in degrees, by index (0x10d38b2) */
    int unknown2c0[4];      /* +0x2c0 */
};

#endif
