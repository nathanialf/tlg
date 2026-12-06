/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_vector.h"

/* derived names: the object at +0x78 of FUN_00373310's object, as far as
 * this function reads it: a sphere, its centre at +0x40 and its radius at
 * +0x64 */
struct Sphere0037a700 { /* derived name */
    u8 unknown0[0x40];
    Float4 center; /* +0x40, derived name */
    u8 unknown50[0x14];
    float radius; /* +0x64, derived name */
};

/* derived names: a point held within `reach` of (x, y, z): a point farther
 * than that is brought to `reach` along the line from (x, y, z), and that
 * position is then put on the sphere's surface (the centre's w kept);
 * a point within reach is given back as it is. FUN_00373310 calls it twice
 * and copies the result over the point. */
// NONMATCHING: 351 bytes against 355, 24 of 81. The base keeps (d * reach *
// unit + from) whole and subtracts the centre from it for all three lanes
// (`vaddss xmm5, xmm5, xmm1` then `vsubss xmm4, xmm5, xmm1`), each stage in
// the order y, x, z (`vmulss xmm5, xmm8, xmm3` first, dy in xmm8, dx in
// xmm10), the centre's x read after the three products; this build regroups
// the x lane as (x - centre.x) + product (`vsubss xmm0, xmm0, xmm8`), the
// centre's x load ranking level with the product, and sums the squares as
// (x2 + z2) + y2. Read, not compiled: something unmovable stands before the
// centre's loads in the base's block, or the moved position has a second
// use. Landed on the way: no value returned in rax and a `ret` on each way
// out (the result an out parameter, not a returned Float4), the staging by
// lanes. Two compiles.
void FUN_0037a700(Float4 *result, const Sphere0037a700 *sphere, float x, float y, float z,
                  const Float4 *point, float reach) /* derived name */
{
    const float dx = point->x - x;
    const float dy = point->y - y;
    const float dz = point->z - z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    const float length = sqrtf(lengthSquared);
    if (length > reach) {
        const float unit = lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / length : 0.0f;
        float toX = dx * reach;
        float toY = dy * reach;
        float toZ = dz * reach;
        const Float4 &center = sphere->center;
        toX *= unit;
        toY *= unit;
        toZ *= unit;
        toX += x;
        toY += y;
        toZ += z;
        float fromX = toX - center.x;
        float fromY = toY - center.y;
        float fromZ = toZ - center.z;
        const float fromSquared = fromX * fromX + fromY * fromY + fromZ * fromZ;
        const float fromUnit =
            fromSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(fromSquared) : 0.0f;
        const float radius = sphere->radius;
        fromX *= fromUnit;
        fromY *= fromUnit;
        fromZ *= fromUnit;
        fromX *= radius;
        fromY *= radius;
        fromZ *= radius;
        *result = Float4(center.x + fromX, center.y + fromY, center.z + fromZ, center.w);
    } else {
        *result = Float4(*point);
    }
}
