/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_plane_clip.h"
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
// NONMATCHING: 347 bytes against 328, 42 of 76 (round 2718C). The base's join (0xa666ba) takes b's first product and
// that less the plane's distance from both of its paths; the build makes both again behind it: one register more, so
// a's y is spilled
int Object00a66610::clip(Float4A *a, Float4A *b) const
{
    if (areBehind(plane, *a, *b))
        return 0;
    cutByPlane(plane, a, b);
    return 1;
}
