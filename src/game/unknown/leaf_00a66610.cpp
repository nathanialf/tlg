/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_plane_clip.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: a class whose destructor does nothing, the vtable at
 * 0x16b2328 (stored by FUN_00733dc0): slot 0 the clip of a segment by its
 * plane, slot 1 an empty body (FUN_00a66780), slot 2 the complete
 * destructor, slot 3 the deleting one (operator delete of the object). The
 * plane at +0x10: its normal and its distance from the origin. */
class Object00a66610 /* derived name */
{
  public:
    virtual int clip(Float4A *a, Float4A *b) const; /* derived name */
    virtual void slot1();                           /* derived name; FUN_00a66780 */
    virtual ~Object00a66610();

  private:
    u8 unknown8[0x8];
    Float4A plane; /* +0x10: derived name */
};

Object00a66610::~Object00a66610() {}

/* derived name: 0 when both ends of the segment lie behind the plane, else
 * 1, the segment cut by it */
int Object00a66610::clip(Float4A *a, Float4A *b) const
{
    const float alongA = along(plane, *a);
    const float da = alongA - plane.w;
    /* read behind the first end and ahead of the test (0xa66648), y and z behind it (0xa66678,
     * 0xa666a8) */
    const float toX = b->x;
    if (da < 0.0f && plane.x * toX + plane.y * b->y + plane.z * b->z - plane.w < 0.0f)
        return 0;
    if (beyond(plane, *b, plane.w) * da > 0.0f)
        return 1;
    const float denominator = beyond(plane, *b, alongA);
    if (fabsf(denominator) > 1e-5f) {
        Float4A point = *a; /* its w kept (0xa66711) */
        const float ratio = -da / denominator;
        const float t = ratio < 0.0f ? 0.0f : (ratio < 1.0f ? ratio : 1.0f);
        point.x += t * (toX - point.x);
        point.y += t * (b->y - point.y);
        point.z += t * (b->z - point.z);
        if (da >= 0.0f)
            *b = point;
        else
            *a = point;
    }
    return 1;
}
