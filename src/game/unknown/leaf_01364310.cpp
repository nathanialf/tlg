/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_element01225c30.h"
#include "tlg_game_value004af700.h"
#include "tlg_game_vector.h"
#include "tlg_simd.h"

/* derived name: the z axis of func_006dbd70.cpp's unit (its VECTOR_Z,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814ca0;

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

/* derived name: the count made at least two and the limit at most the count
 * (one when it is zero), the entries past the count removed from the back
 * of all six arrays together, then the rest cleared */
void Record01364310::reset()
{
    count0 = std::max(2u, count0);
    limit98 = limit98 ? std::min(count0, limit98) : 1;
    for (unsigned size = values20.size(); size > count0; --size) {
        const unsigned last = size - 1;
        vectors8.removeSwap(last);
        values20.removeSwap(last);
        values50.removeSwap(last);
        values38.removeSwap(last);
        values68.removeSwap(last);
        values80.removeSwap(last);
    }
    vectorc0 = _mm_setzero_ps();
    for (int i = 0; i < 9; ++i)
        points[i].set(D_5814ca0);
    unknown178 = 0;
    unknown17c = 0;
    unknown184 = 0;
    unknown188 = 0;
    unknown18c = 0;
    for (int i = 0; i < 4; ++i)
        unknown164[i] = 0;
    unknown190 = 0.2f;
    for (int i = 0; i < 8; ++i)
        unknown194[i] = 0;
    unknown1b4 = 180.0f;
    for (int i = 0; i < 8; ++i)
        unknown1d0[i] = 0;
    for (int i = 0; i < 4; ++i)
        unknown1b8[i] = 0;
    unknown1c8 = 0;
}

/* FUN_013609d0: ten entries made in the six arrays (a zero vector and five
 * zero words each), the limit 2, the fixed words and the unit's z axis, the
 * reset, then 90 degrees at +0x1cc. */
Record01364310::Record01364310()
{
    count0 = 10;
    for (unsigned i = 0; i < count0; ++i) {
        vectors8.push(Rotation01225c30());
        values20.push(0);
        values50.push(0);
        values38.push(0);
        values68.push(0);
        values80.push(0);
    }
    limit98 = 2;
    unknown160 = 3;
    unknown174 = 1e-5f;
    unknown180 = 1e-5f;
    unknown9c = 1;
    valuea0.set(D_5814ca0);
    unknownb0 = 0;
    unknownb4 = 0.1f;
    reset();
    unknown1cc = 90.0f;
}
