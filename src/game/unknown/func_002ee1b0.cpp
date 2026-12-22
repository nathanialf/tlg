/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_heading.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: FUN_002ee1b0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then one name from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca420[7];

Name D_57cc060(D_15ca420, false);

/* derived names: which of `count` equal sectors round a point lies in, seen
 * from (x, z) on the ground, the sectors counted from this file's VECTOR_X
 * about y (called four times by FUN_002e9ef0): the direction normalised (0
 * for none), its angle from x in degrees (acosf of the clamped dot product,
 * 360 less it on the other side), then the nearest sector, the one below and
 * the one above, each 0 past the last. 0 for no sectors, else 1. */
// NONMATCHING: 87/92, 400 bytes as the base (round 2168B, in a mini with heading.cpp): operand
// orders only. The base has the scale first in both products (0x2ee685), the heading first in
// both of the cosine's and x's product first in its sum, with x's product computed first; here
// the axis is first and z's product leads the sum. Written z first with the pair read once
// (three compiles) every operand order is the base's but z's product is computed first.
int FUN_002ee610(unsigned count, const Float4 *point, unsigned *sectors, float x, float,
                 float z) /* derived name */
{
    if (count == 0)
        return 0;
    const Float4 axis(VECTOR_X);
    Float4 heading(point->x - x, 0.0f, point->z - z, 0.0f);
    normalizeXZ(heading);
    float angle = degreesBetweenXZ(heading, axis);
    if (axis.z * heading.x - axis.x * heading.z < 0.0f)
        angle = 360.0f - angle;
    const float sector = count / 360.0f * angle;
    const unsigned nearest = floorf(sector + 0.5f);
    sectors[0] = nearest < count ? nearest : 0;
    const unsigned below = floorf(sector);
    sectors[1] = below < count ? below : 0;
    const unsigned above = ceilf(sector);
    sectors[2] = above < count ? above : 0;
    return 1;
}
