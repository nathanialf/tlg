/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: where the line from `origin` towards the target point
 * meets the plane through the point p with the normal n: nothing when the
 * target is on the origin or the line runs along the plane; else the point,
 * with the origin's w. Called by FUN_00f4de30; the same bytes at 0x1214ae0.
 * The reciprocal square root is taken before the check so that the
 * MachineCombiner keeps the squared length as (y*y + x*x) + z*z (cookbook
 * 3265). */
// NONMATCHING: 263 bytes against 274, two classes: (1) the Newton step: the
// build's MachineCombiner rewrites (r*r)*x as r*(r*x) (0xf85680's class:
// the -3.0 add folded at isel gives the root a latency of 0); with the
// reciprocal square root after the check the step is the base's and the sum
// is reassociated instead; (2) the parameter: the base has two trees,
// ((-(ox*nx) - oy*ny) - oz*nz) + ((py*ny + px*nx) + pz*nz) with the negation
// an xor; the forms tried give one linear tree factored by nx (`(px - ox) *
// nx`, `-(o.n) + p.n`, `-o.x*nx - ...`) or p.n - o.n (this one)
int FUN_00f53860(Float4 *out, const Float4 &origin, float px, float py, float pz, float nx,
                 float ny, float nz, float tx, float ty, float tz) /* derived name */
{
    float dx = tx - origin.x;
    float dy = ty - origin.y;
    float dz = tz - origin.z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    const float inverse = 1.0f / sqrtf(lengthSquared);
    if (lengthSquared < 1e-30f)
        return 0;
    dx *= inverse;
    dy *= inverse;
    dz *= inverse;
    const float along = dx * nx + dy * ny + dz * nz;
    if (!(fabsf(along) > 1e-10f))
        return 0;
    const float d = -(px * nx + py * ny + pz * nz);
    const float t = -(origin.x * nx + origin.y * ny + origin.z * nz + d) / along;
    *out = Float4(origin.x + t * dx, origin.y + t * dy, origin.z + t * dz, origin.w);
    return 1;
}
