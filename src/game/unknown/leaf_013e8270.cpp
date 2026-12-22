/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* The magnitude written out, not fabsf (as leaf_00758090.cpp): the compare of
 * the sum of squares is what the vectorizer starts from to join the pair's
 * loads and products (0x13e8276, 0x13e8282); a sum handed to fabsf joins
 * nothing. */
static inline float absolute(float x) /* derived name */
{
    return x > 0.0f ? x : -x;
}

/* derived name: the angle of a pair in degrees, 0 when the pair is shorter
 * than the epsilon */
static inline float degreesOf(float x, float y) /* derived name */
{
    const float lengthSquared = x * x + y * y;
    if (absolute(lengthSquared) > 1e-5f) {
        const float inverse = 1.0f / sqrtf(lengthSquared);
        return atan2f(x * inverse, y * inverse) * 57.295776f;
    }
    return 0.0f;
}

/* derived names: a value blended from four by a direction's angle: the
 * angle in degrees of the direction's y and z (atan2f of the normalized
 * pair, 0 when the pair is shorter than the epsilon), then 0 gives w, 90
 * gives x, -90 gives y and 180 or -180 gives z, linearly between each two
 * (called by FUN_010c1ce0, FUN_01114f30, FUN_011a7d40, FUN_012cdb50,
 * FUN_013e6c90 and FUN_01428de0, the values a Float4 on their stacks). */
float FUN_013e8270(const Float4 &direction, const Float4 &values) /* derived name */
{
    const float angle = degreesOf(direction.y, direction.z);
    const float x = values.x;
    const float y = values.y;
    const float z = values.z;
    const float w = values.w;
    if (angle > 0.0f) {
        if (angle > 90.0f) {
            const float t = (angle - 90.0f) * (1.0f / 90.0f);
            return (1.0f - t) * x + t * z;
        }
        const float t = angle * (1.0f / 90.0f);
        return w * (1.0f - t) + t * x;
    }
    if (angle >= -90.0f) {
        const float t = angle * (-1.0f / 90.0f);
        return w * (1.0f - t) + t * y;
    }
    const float t = (-90.0f - angle) * (1.0f / 90.0f);
    return (1.0f - t) * y + t * z;
}
