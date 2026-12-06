/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_array.h"
#include "tlg_game_value004af700.h"
#include "tlg_game_vector.h"
#include "tlg_simd.h"

/* derived name: the z axis of func_006dbd70.cpp's unit (its VECTOR_Z,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814ca0;

/* derived names: a 0x1f0-byte record FUN_006d5f00 holds six of, reset by
 * FUN_006d5f00, FUN_006d62b0, FUN_006dbf70 and FUN_013609d0 (their bodies
 * not traced): a count, six parallel arrays (a vector and five words per
 * entry), a limit, a vector, nine points, cleared words and two floats */
struct Record01364310 {              /* derived name */
    unsigned count0;                 /* +0x0 */
    Array05943280<Vector4> vectors8; /* +0x8 */
    Array05943280<u32> values20;     /* +0x20 */
    Array05943280<u32> values38;     /* +0x38 */
    Array05943280<u32> values50;     /* +0x50 */
    Array05943280<u32> values68;     /* +0x68 */
    Array05943280<u32> values80;     /* +0x80 */
    unsigned limit98;                /* +0x98 */
    u8 unknown9c[0x24];
    Vec4 vectorc0;           /* +0xc0 */
    Value004af700 points[9]; /* +0xd0 */
    u8 unknown160[0x4];
    int unknown164[4]; /* +0x164 */
    u8 unknown174[0x4];
    int unknown178; /* +0x178 */
    int unknown17c; /* +0x17c */
    u8 unknown180[0x4];
    int unknown184;    /* +0x184 */
    int unknown188;    /* +0x188 */
    int unknown18c;    /* +0x18c */
    float unknown190;  /* +0x190 */
    int unknown194[8]; /* +0x194 */
    float unknown1b4;  /* +0x1b4 */
    int unknown1b8[4]; /* +0x1b8 */
    int unknown1c8;    /* +0x1c8 */
    u8 unknown1cc[0x4];
    int unknown1d0[8]; /* +0x1d0 */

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
