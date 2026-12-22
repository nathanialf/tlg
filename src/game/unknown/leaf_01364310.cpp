/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_record01364310.h"
#include "tlg_game_value004af700.h"
#include "tlg_game_vector.h"
#include "tlg_simd.h"

/* derived name: the z axis of func_006dbd70.cpp's unit (its VECTOR_Z,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814ca0;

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
