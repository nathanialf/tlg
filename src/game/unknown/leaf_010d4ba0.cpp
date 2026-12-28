/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_box00ff2bf0.h"
#include "tlg_math.h"

/* derived names: a region across a place's x and z axes: the two planes through the place, its y and
 * z axes' lanes, the place and the box about four points of it (FUN_010d2680 and FUN_012de4f0 make
 * one each); not traced further */
struct Region010d4ba0 { /* derived name */
    Region010d4ba0(const Float4A &place, const Float4A &rotation);

    Float4A across;  /* +0x0: the x axis and the plane's distance */
    Float4A up;      /* +0x10: the y axis */
    Float4A forward; /* +0x20: the z axis and the plane's distance */
    Float4A center;  /* +0x30 */
    float unknown40; /* +0x40: 1.5 */
    Box00ff2bf0 box; /* +0x50 */
};

/* FUN_010d4ba0 */
// NONMATCHING: 726 bytes for 726, 138 of 165 instructions in place (round 2930F, a mini). Left: the box's
// third point: the base loads the place's x (0x10d4dfe) and adds the z axis's from memory (0x10d4e0f),
// the build adds the place's x to the z axis's, which it holds in a register
Region010d4ba0::Region010d4ba0(const Float4A &place, const Float4A &rotation)
    : across(0.0f, 0.0f, 0.0f, 0.0f), forward(0.0f, 0.0f, 0.0f, 0.0f)
{
    const AxisValue01353470 x = axisX(rotation);
    across = Float4A(x.x, x.y, x.z, -(x.x * place.x + x.y * place.y + x.z * place.z));
    up = axisY(rotation);
    const AxisValue01353470 z = axisZ(rotation);
    forward = Float4A(z.x, z.y, z.z, -(z.x * place.x + z.y * place.y + z.z * place.z));
    center = place;
    unknown40 = 1.5f;
    box = Box00ff2bf0();
    box.add(place.x + up.x, place.y + up.y, place.z + up.z);
    box.add(place.x - up.x, place.y - up.y, place.z - up.z);
    box.add(place.x + forward.x + up.x, place.y + forward.y + up.y, place.z + forward.z + up.z);
    box.add(place.x + forward.x - up.x, place.y + forward.y - up.y, place.z + forward.z - up.z);
}
