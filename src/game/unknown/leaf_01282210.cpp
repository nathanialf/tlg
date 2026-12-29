/* src/game/unknown/leaf_01282210.cpp: a point laid on a plane, and the first
 * text of the function that calls it. */
#include "tlg_game_object016c2e58.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_frame.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_device_thunk.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* FUN_0128e5a0: the point moved along the normal onto the plane through
 * another point; a normal without length leaves it. The normal and the plane's
 * point by reference: the link passes their lanes in xmm0 to xmm5. Never
 * inlined (D106): its nine calls are calls (the first at 0x1283f1e). */
static NOINLINE void FUN_0128e5a0(Float4A *point, const Float4A &normal,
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

// NONMATCHING: a first text of the stretches 0x1283bff to 0x1283c4f, 0x1283e1c to 0x1283e31 and
// 0x1283f16 to 0x1283f1e alone; left out are the rest of the function, the track's state (0x1283c35),
// the entries' other three points (0x1283e3a to 0x1283e5b), the two lengths along the axis
// (0x1283e64 to 0x1283f0d) and what reads the point behind the call.
// This text is 164 bytes against 23647, 2 of 3849 instructions equal.
/* derived names: the first point of the first entry is laid on the plane
 * through the slope's first frame, across that frame's y axis */
void Object016c2e58::FUN_01282210()
{
    const Frame016c1128 frame = slopea90.frame();
    Float4A axis;
    FUN_013533f0(&axis, frame.unknown10.xyzw);
    Float4A point = entriesc20.at(0).unknown0;
    FUN_0128e5a0(&point, axis, frame.unknown0);
}
