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
    /* the point's distance from the origin along the normal */
    float along(const Float4 &p) const /* derived name */
    {
        return normalX * p.x + normalY * p.y + normalZ * p.z;
    }

    /* how far the point lies along the normal beyond a distance: the
     * plane's (0xa66688, 0xa666b6) or another point's (0xa666e1) */
    float beyond(const Float4 &p, float from) const /* derived name */
    {
        return normalX * p.x + normalY * p.y + normalZ * p.z - from;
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
// NONMATCHING: 347 bytes against 328, 42 of 76 (round 2714C): every sum is the base's (a's distance along the
// normal whole, 0xa66665; b's first product less the plane's distance, 0xa66688 and 0xa666b6, or less a's,
// 0xa666e1). Left: the base's join (0xa666ba) takes b's first product and that less the distance from both of
// its paths, the build makes both again behind it: one register more, so a's y is spilled
int Object00a66610::clip(Float4 *a, Float4 *b) const
{
    const float alongA = along(*a);
    const float da = alongA - distance;
    if (da < 0.0f && beyond(*b, distance) < 0.0f)
        return 0;
    if (beyond(*b, distance) * da > 0.0f)
        return 1;
    const float denominator = beyond(*b, alongA);
    if (fabsf(denominator) > 1e-5f) {
        const float ratio = -da / denominator;
        const float t = ratio < 0.0f ? 0.0f : (ratio < 1.0f ? ratio : 1.0f);
        const Float4 point(a->x + t * (b->x - a->x), a->y + t * (b->y - a->y),
                           a->z + t * (b->z - a->z), a->w);
        if (da < 0.0f)
            *a = point;
        else
            *b = point;
    }
    return 1;
}
