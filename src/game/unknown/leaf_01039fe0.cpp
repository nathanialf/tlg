/* src/game/unknown/leaf_01039fe0.cpp: a point laid on a plane, and the first
 * text of the function that calls it. */
#include "tlg_game_object016c0ed8.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_frame.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_device_thunk.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* FUN_01047520: the point moved along the normal onto the plane through
 * another point; a normal without length leaves it. The normal and the plane's
 * point by reference: the link passes their lanes in xmm0 to xmm5. Never
 * inlined (D106): its 21 calls are calls (the first at 0x103c365). */
static NOINLINE void FUN_01047520(Float4A *point, const Float4A &normal,
                                  const Float4A &origin) /* derived name */
{
    if (fabsf(normal.x) < 1e-10f && fabsf(normal.y) < 1e-10f && fabsf(normal.z) < 1e-10f)
        return;
    const float scale =
        1.0f / sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
    const float x = normal.x * scale;
    const float y = normal.y * scale;
    const float z = normal.z * scale;
    const float d = -(point->x * x + point->y * y + point->z * z);
    const float distance = (x * origin.x + y * origin.y + z * origin.z) + d;
    const Float4A move(distance * x, distance * y, distance * z, 0.0f);
    *point = Float4A(point->x + move.x, point->y + move.y, point->z + move.z, point->w);
}

// NONMATCHING: a first text of the stretches 0x103c018 to 0x103c039, 0x103c1ef to 0x103c223 and
// 0x103c27b to 0x103c4e0 alone; left out are the rest of the function, the flag's test (0x103c039),
// the track's state (0x103c20a) and the second entry's two points with their rays.
// This text is 635 bytes against 46016, 4 of 7763 instructions equal.
/* derived names: the first entry's two points are laid on the plane through the
 * slope's first frame, across that frame's y axis; a ray for each runs from
 * above the plane to below it */
void Object016c0ed8::FUN_01039fe0()
{
    const Frame016c1128 frame = slopeab0.frame();
    Float4A axis;
    FUN_013533f0(&axis, frame.unknown10.xyzw);
    track270.rays().count = 4;
    Member013455b0 *rays = track270.rays().items;
    const float up = _ray_length_diff_P;
    const float down = -_ray_length_diff_M;
    const Float4A above(axis.x * up, axis.y * up, axis.z * up, 0.0f);
    const Float4A below(axis.x * down, axis.y * down, axis.z * down, 0.0f);
    Float4A first = entriesc40.at(0).unknown0;
    FUN_01047520(&first, axis, frame.unknown0);
    rays[0].rotation0 = Float4A(first.x + above.x, first.y + above.y, first.z + above.z, first.w);
    rays[0].rotation10 = Float4A(first.x + below.x, first.y + below.y, first.z + below.z, first.w);
    Float4A second = entriesc40.at(0).unknown10;
    FUN_01047520(&second, axis, frame.unknown0);
    rays[1].rotation0 =
        Float4A(second.x + above.x, second.y + above.y, second.z + above.z, second.w);
    rays[1].rotation10 =
        Float4A(second.x + below.x, second.y + below.y, second.z + below.z, second.w);
}
