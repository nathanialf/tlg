/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_aim010c25d0.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_object016d51e0.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: a point moved onto a plane given by its normal and a point
 * of it, along the normal made unit length; nothing is done for a normal
 * whose three components are all under 1e-10 in size. Local to this file
 * (the base holds one copy per file that uses it: FUN_0101e3a0,
 * FUN_010c37e0, FUN_0113e1a0, FUN_012cf650), the normal by reference and
 * the plane's point by value: the link passes their lanes in xmm0 to xmm5.
 * Never inlined (D106): its one call in the base, 0x100ec03 in FUN_0100e910,
 * is a call. */
static NOINLINE void FUN_01015a70(Float4A *point, const Float4A &normal,
                                  Float4A origin) /* derived name */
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

// NONMATCHING: a first text of the stretch 0x100eab4 to 0x100ec08 alone (352 of 7737 bytes); the
// rest is not written. The base takes the point 0x100e9c3 to 0x100ea95 make from the model's one
// and the camera's place; the text takes the model's own. What reads the two points is not written.
/* derived names: the point seen from the target's eighth bone, and the
 * point laid on the plane across that bone */
void Object016c0bc0::slot4()
{
    FadeTarget013d2490 *target = owner->target;
    FadeTargetEntry013d2490 &entry = target->entries[7];
    if (!entry.unknown90) {
        const int pose = target->unknown28[7];
        model->FUN_013ce2d0(&entry.unknown50.unknown0, pose, model->poses);
        model->FUN_013ce660(&entry.unknown50.unknown10, pose, model->poses);
        entry.unknown90 = 1;
    }
    const Frame016c1128 &frame = entry.unknown50;
    Float4A point(model->unknown2a0);
    Float4A local(point.x - frame.unknown0.x, point.y - frame.unknown0.y,
                  point.z - frame.unknown0.z, point.w);
    FUN_0135b050(&frame.unknown10, &local);
    const AxisValue01353470 side = axisX(frame.unknown10.xyzw);
    FUN_01015a70(&point, side, frame.unknown0);
}
