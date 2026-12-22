/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clamp.h"
#include "tlg_game_object016aed28.h"
#include "tlg_libc.h"

/* derived name: the epsilon whose square bounds a length worth normalizing
 * (0x2edbe6fe, tlg_game_vector.h's VECTOR_EPSILON_SQ_VALUE) */
static const float VOLUME_EPSILON = 1e-5f;

/* derived names: the bounds slot 43 clamps each axis's ratio to, referenced
 * by address (the clamp's `lea` of each lane: 0x15572e0, 0x15572e4,
 * 0x15572e8 and 0x15574d0, 0x15574d4, 0x15574d8) */
static const Float4Data D_15572e0 = {0.0f, 0.0f, 0.0f, 0.0f};
static const Float4Data D_15574d0 = {1.0f, 1.0f, 1.0f, 1.0f};

/* derived names: slot 43 of the class at 0x16aed28, the falloff: 1 where
 * slot 44 places the point (in the volume's unit space) inside, 0 inside
 * the inner clip; else the point taken into the falloff's space (less the
 * offset at +0x530, over the half extents at +0x520: Shape 0 each axis
 * its own, Shape 3 z over x's, the round shapes all over x's) and 0 when
 * slot 44 puts it outside that too. Between the two, the boxes (Shape 0
 * and 3) give the product over the axes of one less the distance past the
 * unit face over the gap to the falloff's face (the offset taken on the
 * point's side, clamped to 0 and 1), the others one less the distance past
 * the unit sphere over the gap along x */
// NONMATCHING: 80/198 single-unit, 963 bytes for 936 (round 1608C). Equal through the first slot 44 test:
// the entry, both slot 44 calls, the frame (0x38: the ratios a Float4A, SROA's slice of x keeps its 16-byte
// alignment at -0x40), the three cases (the point taken by value into offsetFrom, so its four words are
// read first; the scales after the offsets, so Reassociate's ranks put the scale first in each product;
// the local's stores merged at the join). Left: the offset's flips. The base reads the three words of
// +0x530 as integers and branches round each `xor eax, 0x80000000` (`vucomiss 0, p; jbe`), then `vmovd`s
// them over; the registration types +0x530 as four floats ("FalloffPosition", kind 7), so the offset is
// negated as a float here and the build selects (`vcmpltss; vblendvps`). A float/word union gave the
// integer words (83/201) and is not kept: it is a second view of one value. Reading the x lane before
// the second switch (36952's order) scores 77/198.
float Object016aed28::slot43(const Float4A &point)
{
    const int where = slot44(point, 1);
    if (where == 1)
        return 1.0f;
    if (where == -1)
        return 0.0f;
    Float4A local;
    switch (unknown4f4) {
    case 0: {
        const Float4A d = offsetFrom(point);
        local = Float4A(d.x * (1.0f / lane(unknown520, 0)), d.y * (1.0f / lane(unknown520, 1)),
                        d.z * (1.0f / lane(unknown520, 2)), d.w);
        break;
    }
    case 3: {
        const Float4A d = offsetFrom(point);
        const float ix = 1.0f / lane(unknown520, 0);
        local = Float4A(d.x * ix, d.y * (1.0f / lane(unknown520, 1)), d.z * ix, d.w);
        break;
    }
    default: {
        const Float4A d = offsetFrom(point);
        const float inverse = 1.0f / lane(unknown520, 0);
        local = Float4A(d.x * inverse, d.y * inverse, d.z * inverse, d.w);
        break;
    }
    }
    if (!slot44(local, 0))
        return 0.0f;
    switch (unknown4f4) {
    case 0:
    case 3: {
        float ox = lane(unknown530, 0);
        float oy = lane(unknown530, 1);
        float oz = lane(unknown530, 2);
        if (point.x < 0.0f)
            ox = -ox;
        if (point.y < 0.0f)
            oy = -oy;
        if (point.z < 0.0f)
            oz = -oz;
        const float gx = ox - 1.0f + lane(unknown520, 0);
        const float gy = oy - 1.0f + lane(unknown520, 1);
        const float gz = oz - 1.0f + lane(unknown520, 2);
        Float4A ratio;
        ratio.x = (fabsf(point.x) - 1.0f) / (gx < VOLUME_EPSILON ? VOLUME_EPSILON : gx);
        ratio.y = (fabsf(point.y) - 1.0f) / (gy < VOLUME_EPSILON ? VOLUME_EPSILON : gy);
        ratio.z = (fabsf(point.z) - 1.0f) / (gz < VOLUME_EPSILON ? VOLUME_EPSILON : gz);
        const float &rx = clampTo(ratio.x, D_15572e0.x, D_15574d0.x);
        const float &ry = clampTo(ratio.y, D_15572e0.y, D_15574d0.y);
        const float &rz = clampTo(ratio.z, D_15572e0.z, D_15574d0.z);
        return (1.0f - rx) * (1.0f - ry) * (1.0f - rz);
    }
    default: {
        float ox = lane(unknown530, 0);
        if (point.x < 0.0f)
            ox = -ox;
        const float length = sqrtf(point.x * point.x + point.y * point.y + point.z * point.z);
        const float gx = ox - 1.0f + lane(unknown520, 0);
        return 1.0f - (length - 1.0f) / (gx < VOLUME_EPSILON ? VOLUME_EPSILON : gx);
    }
    }
}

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
    const Float4A *m = worldMatrix.rows;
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
// NONMATCHING: 144/149 single-unit, 675 bytes as the base's (round 1874S, two compiles). Cases 1 and 2
// read the point's lanes once after slot 19 and return `unit * z`: their two tails are one block
// (`vmulss xmm0, xmm2, xmm0`, 0x840649) and case 3's stays its own (0x8406e7), as in the base (read
// again at the return, z outranked the unit in Reassociate and all three tails merged into one). Left:
// case 2's z is loaded with x and y ahead of the squares; the base loads x and y, squares and adds
// them, then loads z (0x8405f5..0x84060a). Round 1876S, one compile: z read in the sum and again for
// the product (`point.z` twice): 57/159, 732 B, the tails split again: EarlyCSE does not join the two
// loads across the unit's select (its merge block starts a new generation) and Reassociate runs before
// GVN, so the second load outranks the unit. Taken back. What is left needs the one load placed after
// the x and y squares: not found in a form that is not a split sum.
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
        const float x = point.x;
        const float z = point.z;
        const float flatSquared = x * x + z * z;
        const float unit =
            flatSquared - VOLUME_EPSILON * VOLUME_EPSILON > 0.0f ? 1.0f / sqrtf(flatSquared) : 0.0f;
        return unit * z >= unknown2c4;
    }
    case 2: {
        const float lengthSquared = point.x * point.x + point.y * point.y + point.z * point.z;
        if (lengthSquared > 1.0f)
            return 0;
        if (inner * inner > lengthSquared)
            return -1;
        if (!(*slot19() < 180.0f))
            return 1;
        const float x = point.x;
        const float y = point.y;
        const float z = point.z;
        const float spaceSquared = x * x + y * y + z * z;
        const float unit = spaceSquared - VOLUME_EPSILON * VOLUME_EPSILON > 0.0f
                               ? 1.0f / sqrtf(spaceSquared)
                               : 0.0f;
        return unit * z >= unknown2c4;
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
