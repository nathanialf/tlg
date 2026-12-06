/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: a value blended from four by a direction's angle: the
 * angle in degrees of the direction's y and z (atan2f of the normalized
 * pair, 0 when the pair is shorter than the epsilon), then 0 gives w, 90
 * gives x, -90 gives y and 180 or -180 gives z, linearly between each two
 * (called by FUN_010c1ce0, FUN_01114f30, FUN_011a7d40, FUN_012cdb50,
 * FUN_013e6c90 and FUN_01428de0, the values a Float4 on their stacks). */
// NONMATCHING: 7/64, 286 bytes against 287: the base loads y and z as one
// pair (`vmovq [rdi+4]`, the squares one `vmulps`, SLP) where this loads
// two floats; and the base keeps the angle a phi of 0 and the product
// (values.z and values.w loaded in the join, then the compares), where
// jump threading here duplicates the zero path and InstCombine folds
// 57.29578 * (1/90) into one constant (stage-1 IR checked). Lead: the
// join's loads (the four values read before the branches, or a lerp
// helper) that keep the join from being threaded.
float FUN_013e8270(const Float4 &direction, const Float4 &values) /* derived name */
{
    const float y = direction.y;
    const float z = direction.z;
    const float lengthSquared = y * y + z * z;
    float angle = 0.0f;
    if (fabsf(lengthSquared) > 1e-5f) {
        const float inverse = 1.0f / sqrtf(lengthSquared);
        angle = atan2f(y * inverse, z * inverse) * 57.29578f;
    }
    if (angle > 0.0f) {
        if (angle > 90.0f) {
            const float t = (angle - 90.0f) * (1.0f / 90.0f);
            return (1.0f - t) * values.x + t * values.z;
        }
        const float t = angle * (1.0f / 90.0f);
        return values.w * (1.0f - t) + t * values.x;
    }
    if (angle >= -90.0f) {
        const float t = angle * (-1.0f / 90.0f);
        return values.w * (1.0f - t) + t * values.y;
    }
    const float t = (-90.0f - angle) * (1.0f / 90.0f);
    return (1.0f - t) * values.y + t * values.z;
}
