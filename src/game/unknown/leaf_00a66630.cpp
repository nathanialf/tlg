/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the object whose vtable is at 0x16b2328
 * (config/vtables.derived.base.txt, stored by its creator FUN_00733dc0), as
 * its slot 0 reads it: a plane, its normal at +0x10 and its distance from
 * the origin at +0x1c. The rest is not traced. */
struct Plane016b2328 { /* derived name */

    /* a point's distance along the normal */
    float along(const Float4 &point) const /* derived name */
    {
        return point.x * normalX + point.y * normalY + point.z * normalZ;
    }

    /* how far a point is in front of the plane (behind it when negative) */
    float side(const Float4 &point) const /* derived name */
    {
        return along(point) - distance;
    }

    u8 unknown0[0x10];
    float normalX;  /* +0x10 */
    float normalY;  /* +0x14 */
    float normalZ;  /* +0x18 */
    float distance; /* +0x1c */
};

/* FUN_00a66630: slot 0 of the vtable at 0x16b2328: a segment from one point
 * to another cut to the plane's front: 0 when both ends are behind it;
 * otherwise, when the ends are on both sides and the segment is not
 * parallel to it, the end behind it is moved to where the segment meets it
 * (its w kept: the first point's, `mov ecx, [rsi+0xc]`), and 1. The
 * second end's side is found again after the test (0xa666a8: both paths
 * compute it) */
// NONMATCHING: 344 bytes for 328, 37 of 76 instructions alike: the first end's distance along the
// normal is one value as in the base (0xa66665). Left: the second side and the length share the second
// end's whole sum here, where the base takes the distance (0xa666b6) and the first end's sum (0xa666e1)
// from the first product and adds the other two behind; a spill (from->y); the products' operands,
// point by normal in the base (0xa66650), normal by point here
int FUN_00a66630(const Plane016b2328 *self, Float4 *from, Float4 *to) /* derived name */
{
    /* the first end's side from its distance along the normal (kept whole
     * for the segment's length below, 0xa66665), the second end's through
     * side() */
    const float fromAlong = self->along(*from);
    const float fromSide = fromAlong - self->distance;
    if (fromSide < 0.0f && self->side(*to) < 0.0f)
        return 0;
    const float toSide = self->side(*to);
    if (fromSide * toSide > 0.0f)
        return 1;
    const float along = self->along(*to) - fromAlong;
    if (fabsf(along) > 1e-5f) {
        const float ratio = -fromSide / along;
        const float t = ratio < 0.0f ? 0.0f : (ratio < 1.0f ? ratio : 1.0f);
        const Float4 cut(from->x + t * (to->x - from->x), from->y + t * (to->y - from->y),
                         from->z + t * (to->z - from->z), from->w);
        if (fromSide < 0.0f)
            *from = cut;
        else
            *to = cut;
    }
    return 1;
}
