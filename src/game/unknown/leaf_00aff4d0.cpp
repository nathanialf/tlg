/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: what FUN_00aff4d0 and FUN_00afe800 are given beside the
 * value: flags at +0x0 (bit 1: the value is an angle, wrapped to one turn;
 * FUN_00afe800 then scales the floats at +0x8 and +0xc); the rest is not
 * traced */
struct Settings00aff4d0 { /* derived name */
    u32 flags;            /* +0x0 */
    u8 unknown4[0x4];
    float unknown8; /* +0x8 */
    float unknownc; /* +0xc */
};

/* derived names: a value follower kept by its owners (at +0x30c0 of
 * FUN_00639070's object): the value it starts from at +0x30, a gain at +0x50;
 * while the gained difference is below zero the int at +0x64 and bit 2 of
 * +0x78 are cleared; FUN_00afe800 moves its point at +0x10 (aligned) towards
 * the target. The rest is not traced. */
struct Follower00aff4d0 { /* derived name */
    u8 unknown0[0x10];
    Float4A point10; /* +0x10 */
    u8 unknown20[0x10];
    float origin; /* +0x30 */
    u8 unknown34[0x1c];
    float gain; /* +0x50 */
    u8 unknown54[0x10];
    int unknown64; /* +0x64 */
    u8 unknown68[0x10];
    u8 flags78; /* +0x78 */
};

/* derived name: the follower moved towards a target (the target's address in
 * rdx, the settings in rcx, two floats), the new point returned through the
 * hidden pointer; not written */
Float4A FUN_00afe800(Follower00aff4d0 *follower, const Float4A &target,
                     const Settings00aff4d0 *settings, float step, float unknown);

/* derived name: whether a float's bits are a NaN's (the exponent all ones and
 * the mantissa not zero; the exponent tested first, 0xaff518) */
static inline bool isNaN(float value)
{
    union {
        float f;
        u32 u;
    } bits;

    bits.f = value;
    return (bits.u & 0x7f800000) == 0x7f800000 && (bits.u & 0x7fffff) != 0;
}

static const float PI = 3.14159265f;          /* derived name */
static const float TWO_PI = 6.28318531f;      /* derived name */
static const float INV_TWO_PI = 0.159154943f; /* derived name */

/* FUN_00aff4d0: the follower given a single value (a cleared vector, its x
 * then set: `vmovaps` of zero, then `vmovss`, 0xaff4f5): the difference from +0x30, as an angle wrapped into one turn when
 * the settings say so (a NaN counts as no difference), times the gain stops
 * the follower when it is below zero;
 * then the follower is moved and the new value's x returned */
float FUN_00aff4d0(Follower00aff4d0 *follower, const Settings00aff4d0 *settings, float value,
                   float step) /* derived name */
{
    Float4A target(0.0f, 0.0f, 0.0f, 0.0f);
    target.x = value;
    float difference = value - follower->origin;
    if (settings->flags & 2) {
        if (isNaN(difference)) {
            difference = 0.0f;
        } else {
            difference -= static_cast<float>(static_cast<int>(difference * INV_TWO_PI)) * TWO_PI;
            while (difference > PI)
                difference -= TWO_PI;
            while (difference < -PI)
                difference += TWO_PI;
        }
    }
    if (difference * follower->gain < 0.0f) {
        follower->unknown64 = 0;
        follower->flags78 &= ~4;
    }
    target = FUN_00afe800(follower, target, settings, step, 0.0f);
    return target.x;
}
