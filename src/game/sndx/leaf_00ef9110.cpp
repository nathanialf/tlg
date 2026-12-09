/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_player.h"
#include "tlg_types.h"

static const float kSndxPi = 3.1415927f;     /* derived name */
static const float kSndxHalfPi = 1.5707964f; /* derived name */

float FUN_00ed3480(float x); /* derived name: the arc tangent (leaf_00ed3480.cpp) */

/* derived names: what FUN_00ef6640 places a sound with (a frame object of
 * that function): its direction in turns, its level and its elevation in
 * turns */
struct Placement00ef9110 { /* derived name */
    u8 unknown0[0x34];
    f32 direction; /* +0x34 */
    f32 level;     /* +0x38 */
    u8 unknown3c[0x8];
    f32 elevation; /* +0x44 */
};

/* derived name: parameter `id` of the 107, 0 past them */
static inline f32 parameterOf(const Parameters00edb7d0 *parameters, u32 id) /* derived name */
{
    return id <= 106 ? parameters->value(id) : 0.0f;
}

/* derived name: `x` without its sign, on the float's bits */
static inline f32 sndxAbs(f32 x) /* derived name */
{
    union {
        f32 f;
        u32 u;
    } bits;

    bits.f = x;
    bits.u &= 0x7fffffff;
    return bits.f;
}

/* derived name: the square root of `x`: a first guess from the exponent
 * halved, then Newton's steps until one moves the root by no more than a
 * hundred-thousandth of the guess */
static inline f32 sndxSqrt(f32 x) /* derived name */
{
    if (x == 0.0f)
        return 0.0f;

    union {
        f32 f;
        s32 i;
    } guess;

    guess.f = x;
    guess.i = ((guess.i - 0x3f800000) >> 1) + 0x3f800000;
    const f32 tolerance = guess.f * 1e-5f;
    f32 root = guess.f;
    f32 previous = 0.0f;
    while (sndxAbs(root - previous) > tolerance) {
        previous = root;
        root = previous + (previous - x / previous) * -0.5f;
    }
    return root;
}

/* derived name: the smaller of `a` and `b` */
static inline f32 sndxMin(f32 a, f32 b) /* derived name */
{
    return a < b ? a : b;
}

/* derived name: the arc tangent of `y` over `x` put in its quadrant */
static inline f32 sndxAtan2(f32 y, f32 x) /* derived name */
{
    if (x == 0.0f)
        return y < 0.0f ? -kSndxHalfPi : kSndxHalfPi;
    if (x < 0.0f) {
        if (y < 0.0f)
            return FUN_00ed3480(y / x) - kSndxPi;
        return FUN_00ed3480(y / x) + kSndxPi;
    }
    return FUN_00ed3480(y / x);
}

/* derived name: an angle in turns, brought into -0.5 to 0.5 */
static inline f32 turnsOf(f32 angle) /* derived name */
{
    const f32 turns = angle / (2.0f * kSndxPi) + 0.5f;
    const f32 fraction = turns - static_cast<int>(turns);
    const f32 wrapped = turns >= 0.0f ? fraction : fraction + 1.0f;
    return wrapped - 0.5f;
}

/* derived name: a sound placed by the point in parameters `id` to `id` + 2
 * (FUN_00ef6640 passes 28 and 31): its direction around the listener (the
 * angle of x over z) added, its level scaled by the distance in that plane
 * (at most 1), its elevation (the angle of y over that distance) added and
 * kept within a quarter turn either way; nothing for the point (0, 0, 1).
 * FUN_00ee70b0 is the same code (FUN_00ee6440 calls it with 28 and 31) */
void FUN_00ef9110(Placement00ef9110 *placement, const Parameters00edb7d0 *parameters,
                  u32 id) /* derived name */
{
    const f32 x = parameterOf(parameters, id);
    const f32 y = parameterOf(parameters, id + 1);
    const f32 z = parameterOf(parameters, id + 2);
    if (x != 0.0f || y != 0.0f || z != 1.0f) {
        const f32 distance = sndxMin(sndxSqrt(x * x + z * z), 1.0f);
        f32 direction = 0.0f;
        if (x != 0.0f || z != 0.0f)
            direction = turnsOf(sndxAtan2(x, z));
        f32 elevation = 0.0f;
        if (y != 0.0f || distance != 0.0f)
            elevation = turnsOf(sndxAtan2(y, distance));
        placement->direction += direction;
        placement->level *= distance;
        placement->elevation = clampValue(placement->elevation + elevation, -0.5f, 0.5f);
    }
}
