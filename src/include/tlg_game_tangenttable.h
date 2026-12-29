/* src/include/tlg_game_tangenttable.h: angles from the table of tangents (game region; docs/TARGETS.md): in line in
 * FUN_01382740 and twice in FUN_0057bba0. Every name here is derived. */
#ifndef TLG_GAME_TANGENTTABLE_H
#define TLG_GAME_TANGENTTABLE_H

#include "tlg_game_ease01401530.h"
#include "tlg_math.h"

/* derived name: a table of angles in degrees, filled by FUN_001bd010 (257 entries, from 0x1bd080): the angle whose
 * tangent is i / 256 */
extern float D_16dd440[257]; /* derived name */

/* derived name: an angle of the first eighth of the circle taken to the
 * quarter its tangent's two parts lie in, by their sign bits: the quarter's
 * part made first (the difference takes the 1.0's register while x's sign is
 * still held in xmm5, 0x1382811), y's sign after the last use of x's (it
 * takes the same xmm5, 0x1382822) */
static inline float quarterAngle(float angle, float y, float x) /* derived name */
{
    const float signX = copySign01401530(1.0f, x);
    return ((1.0f - signX) * 90.0f + angle * signX) * copySign01401530(1.0f, y);
}

/* derived name: the angle of (x, y) in degrees, -180 to 180, from the table
 * of tangents; 0 where both parts are under 1e-5. Each part's size is a choice by its sign: FUN_0057bba0 keeps the
 * comparison where the part is a difference (0x57bbea) */
static inline float angleOf(float y, float x) /* derived name */
{
    const float ax = x > 0.0f ? x : -x;
    const float ay = y > 0.0f ? y : -y;
    float angle;
    if (ax > ay) {
        if (!(ax >= 1e-5f))
            return 0.0f;
        angle = D_16dd440[static_cast<int>(ay * 256.0f / ax)];
    } else {
        if (!(ay >= 1e-5f))
            return 0.0f;
        angle = 90.0f - D_16dd440[static_cast<int>(ax * 256.0f / ay)];
    }
    return quarterAngle(angle, y, x);
}

#endif
