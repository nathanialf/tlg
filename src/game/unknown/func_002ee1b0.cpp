/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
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

/* derived name: a value kept to [low, high] */
static inline float clamp002ee610(float value, float low, float high)
{
    if (value > high)
        return high;
    if (value < low)
        return low;
    return value;
}

/* derived names: which of `count` equal sectors round a point lies in, seen
 * from (x, z) on the ground, the sectors counted from this file's VECTOR_X
 * about y (called four times by FUN_002e9ef0): the direction normalised (0
 * for none), its angle from x in degrees (acosf of the clamped dot product,
 * 360 less it on the other side), then the nearest sector, the one below and
 * the one above, each 0 past the last. 0 for no sectors, else 1. */
// NONMATCHING: 13/92, 368 bytes for 400 (two compiles). Left: (a) the base reads VECTOR_X's x
// and z as integers at the top (`mov ecx/eax, [rip]`, `vmovd` after the scale) where this build
// loads floats after it, with the Float4Data copy and with the Float4 constructor alike; (b) the
// first clamp stays three branches in the base (`ja` to 1, `jae` keeps the value, else -1) and
// the second `vminss` then a select; here both fold into one max/select/min. Next: the type
// the base copies the axis through (an integer copy before the arithmetic).
// Round 1711E (1 compile): the axis copied at the top puts its two loads where the base has them
// (after the point's, 0x2ee633), still as floats (14/92): InstCombine turns an int load whose one use
// is the bitcast back into a float load, so the base's int loads have a second user in its IR.
int FUN_002ee610(unsigned count, const Float4 *point, unsigned *sectors, float x, float,
                 float z) /* derived name */
{
    if (count == 0)
        return 0;
    const Float4 axis(reinterpret_cast<const Float4Data &>(VECTOR_X));
    float dx = point->x - x;
    float dz = point->z - z;
    const float lengthSquared = dx * dx + dz * dz;
    const float scale = lengthSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    dx = scale * dx;
    dz = scale * dz;
    const float cosine = clamp002ee610(dx * axis.x + dz * axis.z, -1.0f, 1.0f);
    float angle = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.29578f;
    if (axis.z * dx - axis.x * dz < 0.0f)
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
