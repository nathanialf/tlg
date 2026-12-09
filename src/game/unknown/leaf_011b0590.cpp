/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: where the line from `origin` toward `target` meets the
 * plane through `point` with the normal `normal`: written to `out` (its w
 * the origin's), nothing written when the two points are one (a squared
 * distance under 1e-30) or the line runs along the plane (the direction's
 * share of the normal within 1e-10). FUN_0119aa00 calls it three times with
 * a plane kept at +0x50 and +0x90 of one object.
 *
 * The executable has it with the target as three floats in xmm0 to xmm2
 * (`vsubss xmm0, xmm0, xmm10` at 0x11b059e): the link's argument promotion
 * of a vector passed by reference, as 0xf52d40 has its three vectors as
 * nine floats (func_00f4dbe0.cpp's crossing). */
// NONMATCHING: no row until FUN_0119aa00, its only caller (three calls), is in the module: the
// promotion is made at the link from the callers. Written with three floats instead (round 1653E, one
// compile, 267 bytes for 266, 9/58) the blocks are the base's and three things differ: (1) the
// squared length is regrouped by the machine combiner ((x2 + z2) + y2; the base keeps (y2 + x2) + z2,
// the IR's order); (2) the plane's offset: the base sums dot(normal, point) apart, (ny*py + nx*px) +
// nz*pz, and adds it last to -(ox*nx) - oy*ny - oz*nz: a value that was one leaf when the unit's
// Reassociate ran, where this build makes one chain of six terms; (3) the result's lanes are all
// computed before the first store in the base (a vector built, then assigned).
void FUN_011b0590(Float4 *out, const Float4 *point, const Float4 *normal, const Float4 *origin,
                  const Float4 &target) /* derived name */
{
    const Float4 from = *origin;
    float dx = target.x - from.x;
    float dy = target.y - from.y;
    float dz = target.z - from.z;
    const float lengthSq = dx * dx + dy * dy + dz * dz;
    if (lengthSq < 1e-30f)
        return;
    const float scale = 1.0f / sqrtf(lengthSq);
    dx *= scale;
    dy *= scale;
    dz *= scale;
    const float slope = dx * normal->x + dy * normal->y + dz * normal->z;
    if (fabsf(slope) <= 1e-10f)
        return;
    const float distance = (point->x * normal->x + point->y * normal->y + point->z * normal->z -
                            (from.x * normal->x + from.y * normal->y + from.z * normal->z)) /
                           slope;
    *out = Float4(from.x + dx * distance, from.y + dy * distance, from.z + dz * distance, from.w);
}
