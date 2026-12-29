/* src/include/tlg_game_point007560c0.h: what FUN_007560c0 and FUN_00758090
 * ask of the two ends of a stretch: which is the nearer to a point, and the
 * point at a share of the way between them (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_POINT007560C0_H
#define TLG_GAME_POINT007560C0_H

#include "tlg_libc.h"
#include "tlg_math.h"

/* The magnitude written out, not fabsf (as leaf_01166300.cpp). */
static inline float absolute(float x) /* derived name */
{
    return x > 0.0f ? x : -x;
}

static inline float distance(const Float4 &a, float x, float y, float z) /* derived name */
{
    const float dx = a.x - x;
    const float dy = a.y - y;
    const float dz = a.z - z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

/* derived name: whichever of a and b is the nearer to c. Defined in
 * leaf_007560c0.cpp beside between(); the link inlines it in FUN_00758090
 * (0x7581ec to 0x758268): the two heights less c's are taken again as a pair
 * (0x75820b) beside the caller's own scalar ones (0x75816f, 0x758173), and
 * the chosen end is an address read through (0x758268 to 0x758275).
 * FUN_007560c0 keeps the distance of the end it takes and chooses in its own
 * body (0x75622a to 0x756239, 0x756330 to 0x756334). */
const Float4 &nearer(const Float4 &a, const Float4 &b, const Float4 &c); /* derived name */

/* derived name: into `out`, the point at t of the way from a to b, with a's
 * w. Defined in leaf_007560c0.cpp beside nearer(); the link inlines it in
 * FUN_00758090, where each product holds the difference first (0x7581cd,
 * 0x7581d1, 0x7581d5). FUN_007560c0 takes its own place by value from
 * lerpPoint(), where each holds t first (0x75629e, 0x7562a2, 0x7562a6). */
void between(Float4 *out, const Float4 &a, const Float4 &b, float t); /* derived name */

/* derived name: the signed distance of a point to the segment a b at the height of c
 * (leaf_00758090.cpp) */
float FUN_00758090(const Float4 *a, const Float4 *b, const Float4 *c, float x, float y, float z);

#endif
