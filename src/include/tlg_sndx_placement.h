/* src/include/tlg_sndx_placement.h: a sound placed by a point of its
 * parameters (FUN_00ef9110, FUN_00ee70b0: the same code in two units of the
 * sndx runtime), and the arithmetic it is done with. Every name here is
 * derived. */
#ifndef TLG_SNDX_PLACEMENT_H
#define TLG_SNDX_PLACEMENT_H

#include "tlg_sndx_player.h"
#include "tlg_types.h"

static const float kSndxPi = 3.1415927f;     /* derived name */
static const float kSndxHalfPi = 1.5707964f; /* derived name */

float FUN_00ed3480(float x); /* derived name: the arc tangent (leaf_00ed3480.cpp) */

/* derived names: what FUN_00ef6640 and FUN_00ee6440 place a sound with (a
 * frame object of theirs): its direction in turns, its level and its
 * elevation in turns */
struct Placement00ef9110 { /* derived name */
    s32 unknown0;
    f32 unknown4;
    f32 unknown8;
    f32 unknownc;
    const u8 *unknown10;
    /* +0x18, +0x20, +0x28: a waveform player's own (its +0x604), its instance's and its count
     * (0xef7b54 to 0xef7b6d); nothing for a submixer (FUN_00ee6440) */
    const u8 *unknown18;
    const u8 *unknown20;
    u32 unknown28;
    f32 unknown2c;
    f32 unknown30;
    f32 direction; /* +0x34 */
    f32 level;     /* +0x38 */
    f32 unknown3c;
    f32 unknown40;
    f32 elevation; /* +0x44 */
    f32 unknown48;
    f32 unknown4c;
    f32 unknown50;
    u8 unknown54[0x4];
    const PlacementWords00ed4be0
        *unknown58; /* +0x58: the instance's own, or a row of D_57adae0 (0xee6953) */
};

/* derived names: what the nodes 7 to 14, 17 to 24 are set with (0xee6b50 to
 * 0xee6cc2, 0xee6dbd to 0xee6e12), and the sixteen values gathered at 0xee6e42 */
struct Filter00ee6440 { /* derived name */
    s32 kind;
    s32 unknown4;
    f32 unknown8;
    f32 unknownc;
    f32 unknown10;
};

struct Send00ee6440 { /* derived name */
    s32 target;
    f32 level;
};

struct Values00ee6440 { /* derived name */
    u32 set;
    u32 changed;
    f32 values[16];
};

extern const PlacementWords00ed4be0 D_57adae0[];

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

#endif
