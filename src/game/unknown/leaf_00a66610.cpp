/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a class whose destructor does nothing, the vtable at
 * 0x16b2328 (stored by FUN_00733dc0): slot 0 the clip of a segment by its
 * plane, slot 1 an empty body (FUN_00a66780), slot 2 the complete
 * destructor, slot 3 the deleting one (operator delete of the object). The
 * plane at +0x10: its normal and its distance from the origin. */
class Object00a66610 /* derived name */
{
  public:
    virtual int clip(Float4 *a, Float4 *b) const; /* derived name */
    virtual void slot1();                         /* derived name; FUN_00a66780 */
    virtual ~Object00a66610();

  private:
    /* how far the point lies in front of the plane */
    float distanceTo(const Float4 &p) const /* derived name */
    {
        return normalX * p.x + normalY * p.y + normalZ * p.z - distance;
    }

    u8 unknown8[0x8];
    float normalX, normalY, normalZ; /* +0x10 */
    float distance;                  /* +0x1c */
};

Object00a66610::~Object00a66610() {}

/* derived name: the segment from a to b cut by the plane, the end behind it
 * moved onto it (its w kept from a): 0 when both ends are behind the plane,
 * else 1, the ends left alone when both are in front or the segment runs
 * along the plane */
// NONMATCHING: 8/77 single-file, 339 bytes against 328 (round 674B): the branches and the products' operands are the
// base's (db tested again under da < 0 and merged by GVN; the normal loaded first); the sums group differently: the
// base keeps a's dot product apart from the distance and works out db as (bx*nx - d) + (by*ny + bz*nz) and the
// denominator from bx*nx, the build as the dot product less d and dotB - dotA; then a's y is spilled
int Object00a66610::clip(Float4 *a, Float4 *b) const
{
    const float da = distanceTo(*a);
    if (da < 0.0f && distanceTo(*b) < 0.0f)
        return 0;
    const float db = distanceTo(*b);
    if (db * da > 0.0f)
        return 1;
    const float denominator = db - da;
    if (!(fabsf(denominator) > 1e-5f))
        return 1;
    float t = -da / denominator;
    t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    const Float4 point(a->x + (b->x - a->x) * t, a->y + (b->y - a->y) * t, a->z + (b->z - a->z) * t,
                       a->w);
    if (da < 0.0f)
        *a = point;
    else
        *b = point;
    return 1;
}
