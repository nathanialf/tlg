/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aed28.h"
#include "tlg_libc.h"

/* derived name: the epsilon whose square bounds a length worth normalizing
 * (0x2edbe6fe, tlg_game_vector.h's VECTOR_EPSILON_SQ_VALUE) */
static const float VOLUME_EPSILON = 1e-5f;

/* derived names: slot 45 of the class at 0x16aed28: nothing (0) while bit 0
 * of the flags at +0x4f8 is set or the transparency at +0x50c is not above
 * zero; else the point taken through the node's transform at +0xb0 (its
 * fourth column the divisor), then tested by slot 43 when bit 3 is set, else
 * by slot 44 with 1 (1 when it answers 1, else 0), the answer times the
 * transparency */
// NONMATCHING: 52/77 single-unit, 373 bytes as the base's (round 1183C, 2 compiles): the divisor's sum is
// regrouped (xa + yb) + (zc + d) where the base keeps d's add last, after y*b + (x*a + z*c) (the MachineCombiner's
// choice, cookbook 3265; the base also loads z first), and the last product's operands are the other way round
// (the base reads the reloaded transparency first: perhaps a product in each arm, sunk)
float Object016aed28::slot45(const Float4A &point)
{
    if (unknown4f8 & 1)
        return 0.0f;
    const float transparency = unknown50c;
    if (transparency <= 0.0f)
        return 0.0f;
    const Float4A *m = transformB0;
    const float inverse = 1.0f / (point.x * m[0].w + point.y * m[1].w + point.z * m[2].w + m[3].w);
    const Float4A local((point.x * m[0].x + point.y * m[1].x + point.z * m[2].x + m[3].x) * inverse,
                        (point.x * m[0].y + point.y * m[1].y + point.z * m[2].y + m[3].y) * inverse,
                        (point.x * m[0].z + point.y * m[1].z + point.z * m[2].z + m[3].z) * inverse,
                        1.0f);
    float value;
    if (unknown4f8 & 8)
        value = slot43(local);
    else
        value = slot44(local, 1) == 1 ? 1.0f : 0.0f;
    return value * transparency;
}

/* derived names: slot 44 of the class at 0x16aed28: where the point (in the
 * volume's unit space) lies: 0 outside the unit box, the unit sphere (Shape
 * 1 and 2) or the unit cylinder about y (Shape 3); -1 inside the inner clip
 * (+0x508, only when `clip` is set); else 1, but for the round shapes with
 * an angle (+0x504, slot 19) under 180 only within the cone about z whose
 * cosine is +0x2c4 (Shape 1 and 3 measure the cosine in the xz plane,
 * Shape 2 in space) */
// NONMATCHING: 92/149 single-unit, 675 bytes as the base's (round 1595C, 8 compiles): the two sphere tests'
// sums come out y*y + (x*x + z*z) (the MachineCombiner's rewrite on a load-folded compare, cookbook 3265)
// where the base keeps (y*y + x*x) + z*z, and Shape 2's reloaded sum after slot 19 the same way
int Object016aed28::slot44(const Float4A &point, int clip)
{
    const float ax = fabsf(point.x);
    const float ay = fabsf(point.y);
    const float az = fabsf(point.z);
    if (ax > 1.0f || ay > 1.0f || az > 1.0f)
        return 0;
    const float inner = clip ? unknown508 : 0.0f;
    switch (unknown4f4) {
    case 0:
        if (inner > ax && clip && inner > ay)
            return inner <= az ? 1 : -1;
        return 1;
    case 1: {
        const float lengthSquared = point.x * point.x + point.y * point.y + point.z * point.z;
        if (lengthSquared > 1.0f)
            return 0;
        if (inner * inner > lengthSquared)
            return -1;
        if (!(*slot19() < 180.0f))
            return 1;
        const float flatSquared = point.x * point.x + point.z * point.z;
        const float unit =
            flatSquared - VOLUME_EPSILON * VOLUME_EPSILON > 0.0f ? 1.0f / sqrtf(flatSquared) : 0.0f;
        return point.z * unit >= unknown2c4;
    }
    case 2: {
        const float lengthSquared = point.x * point.x + point.y * point.y + point.z * point.z;
        if (lengthSquared > 1.0f)
            return 0;
        if (inner * inner > lengthSquared)
            return -1;
        if (!(*slot19() < 180.0f))
            return 1;
        const float spaceSquared = point.x * point.x + point.y * point.y + point.z * point.z;
        const float unit = spaceSquared - VOLUME_EPSILON * VOLUME_EPSILON > 0.0f
                               ? 1.0f / sqrtf(spaceSquared)
                               : 0.0f;
        return point.z * unit >= unknown2c4;
    }
    case 3: {
        const float x = point.x;
        const float z = point.z;
        const float flatSquared = x * x + z * z;
        if (flatSquared > 1.0f)
            return 0;
        if (inner * inner > flatSquared)
            return -1;
        if (!(*slot19() < 180.0f))
            return 1;
        const float unit =
            flatSquared - VOLUME_EPSILON * VOLUME_EPSILON > 0.0f ? 1.0f / sqrtf(flatSquared) : 0.0f;
        return unit * z >= unknown2c4;
    }
    }
    return 0;
}
