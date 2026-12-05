/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: a point of three floats (the twelve bytes read) */
struct Point00616f50 { /* derived name */
    float x;
    float y;
    float z;
};

/* The magnitude written out, not fabsf (as leaf_01166300.cpp). */
static inline float absolute(float x) /* derived name */
{
    return x > 0.0f ? x : -x;
}

/* derived name: where the segment a0 a1 crosses the segment b0 b1 seen from
 * above (in x and z; the height is a's at the crossing): false when they are
 * parallel, either has no length, or the crossing lies outside either */
// NONMATCHING: the b corners arrive as six floats: the link's ArgumentPromotion of a unit-local callee taking `const Point &` (docs/NOTES.md, the float-argument copies class; needs its callers 0x45ce80 and 0x63f280 in the unit); written with the floats, the unit's Reassociate ranks them as arguments and orders every product the other way (14/145).
// Round 679C: returns int (the base's entry `xor eax, eax`, `mov eax, 1` before the stores, its caller's
// `mov ebx, eax`): 138 instructions against 140 (145 as bool), the 0 and the 1 the base's.
int FUN_00616f50(Float4 *crossing, const Point00616f50 *a0, const Point00616f50 *a1, float b0x,
                 float b0y, float b0z, float b1x, float b1y, float b1z)
{
    const float ax = a1->x - a0->x;
    const float az = a1->z - a0->z;
    const float bx = b1x - b0x;
    const float bz = b1z - b0z;
    /* each segment's line as A x + B z = C */
    const float lineA1 = a1->z - a0->z;
    const float lineB1 = a0->x - a1->x;
    const float lineA2 = b1z - b0z;
    const float lineB2 = b0x - b1x;
    const float denominator = lineB2 * lineA1 - lineA2 * lineB1;
    if (denominator == 0.0f)
        return 0;
    const float ay = a1->y - a0->y;
    if (!(sqrtf(ax * ax + ay * ay + az * az) > 0.0f))
        return 0;
    const float by = b1y - b0y;
    if (!(sqrtf(bx * bx + by * by + bz * bz) > 0.0f))
        return 0;

    const float lineC1 = lineA1 * a0->x + lineB1 * a0->z;
    const float lineC2 = lineA2 * b0x + lineB2 * b0z;
    const float x = (lineB2 * lineC1 - lineB1 * lineC2) / denominator;
    const float z = (lineA1 * lineC2 - lineA2 * lineC1) / denominator;
    const float t = absolute(ax) >= absolute(az) ? (x - a0->x) / ax : (z - a0->z) / az;
    const float u = absolute(bx) >= absolute(bz) ? (x - b0x) / bx : (z - b0z) / bz;
    if (t < 0.0f || t > 1.0f || u < 0.0f || u > 1.0f)
        return 0;
    crossing->x = x;
    crossing->y = a0->y + t * ay;
    crossing->z = z;
    crossing->w = 0.0f;
    return 1;
}
