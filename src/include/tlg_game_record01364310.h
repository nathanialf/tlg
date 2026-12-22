/* src/include/tlg_game_record01364310.h: a record of six parallel arrays and a limit (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD01364310_H
#define TLG_GAME_RECORD01364310_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_element01225c30.h"
#include "tlg_game_value004af700.h"
#include "tlg_simd.h"

/* derived names: a 0x1f0-byte record FUN_006d5f00 holds six of, reset by
 * FUN_006d5f00, FUN_006d62b0, FUN_006dbf70 and FUN_013609d0 (their bodies
 * not traced): a count, six parallel arrays (a vector and five words per
 * entry), a limit, a vector, nine points, cleared words and two floats.
 * The entries' vector is four floats with no constructor (the header's
 * Rotation01225c30: FUN_013609d0 appends a value-initialised one from the
 * frame, `vxorps; vmovaps [rbp-0x40]` and the copy after the growth, under
 * the stack guard; a vector class with a constructor is folded to a zero
 * stored straight into the block). The arrays carry the lock word at +0x14
 * that the constructor clears. */
struct Record01364310 {                       /* derived name */
    unsigned count0;                          /* +0x0 */
    Array01343a80<Rotation01225c30> vectors8; /* +0x8 */
    Array01343a80<u32> values20;              /* +0x20 */
    Array01343a80<u32> values38;              /* +0x38 */
    Array01343a80<u32> values50;              /* +0x50 */
    Array01343a80<u32> values68;              /* +0x68 */
    Array01343a80<u32> values80;              /* +0x80 */
    unsigned limit98;                         /* +0x98 */
    int unknown9c;                            /* +0x9c */
    Value004af700 valuea0;                    /* +0xa0 */
    int unknownb0;                            /* +0xb0 */
    float unknownb4;                          /* +0xb4 */
    u8 unknownb8[0x8];
    Vec4 vectorc0;           /* +0xc0 */
    Value004af700 points[9]; /* +0xd0 */
    int unknown160;          /* +0x160 */
    int unknown164[4];       /* +0x164 */
    float unknown174;        /* +0x174 */
    int unknown178;          /* +0x178 */
    int unknown17c;          /* +0x17c */
    float unknown180;        /* +0x180 */
    int unknown184;          /* +0x184 */
    int unknown188;          /* +0x188 */
    int unknown18c;          /* +0x18c */
    float unknown190;        /* +0x190 */
    int unknown194[8];       /* +0x194 */
    float unknown1b4;        /* +0x1b4 */
    int unknown1b8[4];       /* +0x1b8 */
    int unknown1c8;          /* +0x1c8 */
    float unknown1cc;        /* +0x1cc */
    int unknown1d0[8];       /* +0x1d0 */

    /* FUN_013609d0 */
    Record01364310();

    void reset(); /* derived name */
};

#endif
