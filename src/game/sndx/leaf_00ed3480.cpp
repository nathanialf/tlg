/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

static const float kSndxHalfPi = 1.5707964f; /* derived name */

/* derived name: the arc tangent's continued fraction to ten terms, for `x`
 * within -1 to 1: x / (1 + x^2 / (3 + 4x^2 / (5 + ... 100x^2 / 21))) */
static inline float sndxAtanFraction(float x) /* derived name */
{
    const float x2 = x * x;
    float f = 21.0f;
    for (int n = 10; n > 0; --n)
        f = static_cast<float>(n * n) * x2 / f + static_cast<float>(2 * n - 1);
    return x / f;
}

/* derived name: the arc tangent of `x`: past 1 or -1 the fraction of 1 / x
 * taken from a quarter turn */
// NONMATCHING: 687 bytes for 687, 89/112 single-unit (round 1479E, 3 compiles): every instruction the
// base's but one placement in each of the three copies: the base loads the shared 9.0 (the n = 5 term's
// add and the n = 3 term's product) at the top of the copy and multiplies x2 by 16 in its place; here
// 9.0 is loaded at its first use and x2 * 16 is computed at the top. The unit's IR is the ten terms in
// order; the fraction written out as one nested expression puts every product first (20/112).
float FUN_00ed3480(float x) /* derived name */
{
    if (x > 1.0f)
        return kSndxHalfPi - sndxAtanFraction(1.0f / x);
    if (x < -1.0f)
        return -kSndxHalfPi - sndxAtanFraction(1.0f / x);
    return sndxAtanFraction(x);
}
