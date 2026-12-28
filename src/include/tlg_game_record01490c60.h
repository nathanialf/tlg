/* src/include/tlg_game_record01490c60.h: the 0x2d0-byte record FUN_012d2630
 * builds four groups of three of, its constructor FUN_01490c60 out of line in
 * func_012dfed0.cpp (the unit whose VECTOR_W, VECTOR_Y and VECTOR_X it
 * copies): Record0140c1c0's fields and constructor in the second of the two
 * units (the two files are one source under two sets of names; game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD01490C60_H
#define TLG_GAME_RECORD01490C60_H

#include "tlg_game_record0140c1c0.h"

struct Record01490c60 { /* derived name */

    /* FUN_01490c60: the members, then the five arrays made four long, the
     * 25 words and the five pointers cleared, the four slots emptied */
    Record01490c60();

    /* derived name: the two axes FUN_012de4f0 hands on for one of its three tries, the
     * angle at +0x2b0 less five degrees from the rotation's x axis (0x12df722) */
    void FUN_012df6f0(unsigned index, Float4A &forward, Float4A &side, const Float4A &normal,
                      const Float4A &rotation) const;

    void *unknown0;                             /* +0x0: null */
    int unknown8;                               /* +0x8: -1 */
    Array01343a80<u32> values10;                /* +0x10: four */
    int unknown28;                              /* +0x28 */
    int unknown2c[5][5];                        /* +0x2c: cleared again by the body */
    int unknown90;                              /* +0x90 */
    Frame016c1128 framea0;                      /* +0xa0 */
    Array01343a80<Frame016c1128> framesc0;      /* +0xc0: four */
    u8 unknownd8[0xc];                          /* +0xd8: not stored */
    int unknowne4;                              /* +0xe4 */
    int unknowne8;                              /* +0xe8 */
    void *unknownf0[5];                         /* +0xf0: 0x28 bytes cleared, widths not traced */
    Vec4 unknown120;                            /* +0x120: zero */
    Float4A unknown130;                         /* +0x130: VECTOR_Y, lane by lane */
    Vec4 unknown140;                            /* +0x140: zero */
    Float4A unknown150;                         /* +0x150: VECTOR_Y, lane by lane */
    u8 unknown160[0x10];                        /* +0x160: not stored */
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
    float unknown2b0[4];    /* +0x2b0: angles in degrees, by index (0x12df722) */
    int unknown2c0[4];      /* +0x2c0 */
};

#endif
