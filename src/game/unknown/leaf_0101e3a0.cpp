/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_object016c0ce0.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: a point moved onto a plane given by its normal and a point
 * of it, along the normal made unit length; nothing is done for a normal
 * whose three components are all under 1e-10 in size. Local to this file
 * (the base holds one copy per file that uses it: FUN_010c37e0,
 * FUN_0113e1a0, FUN_012cf650), the normal and the plane's point by
 * reference: the link passes their lanes in xmm0 to xmm5. Never inlined
 * (D106): its four calls (0x1019bbb, 0x1019c75, 0x1019d2a, 0x1019ddd) are
 * calls, all in FUN_01017500. */
static NOINLINE void FUN_0101e3a0(Float4A *point, const Float4A &normal,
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

// NONMATCHING: 706 of 15085 bytes, a first text of the stretches 0x10177e7 to 0x101784a (its test
// of the word at +0x1ac, 0x1017812, is not written) and 0x1019a8d to 0x1019e58 alone; the rest is
// not written. The base copies the frame at +0x250 (track230's); the text copies
// record7b0's, which 0x1018c86 sets from it. What reads the two points is not written.
/* derived names: each of the two feet's points laid on the frame's level
 * plane, then on the plane across it; the step between the two, times the
 * registered _leg_stance_offset, is added to the frame's own point */
void Object016c0ce0::FUN_01017500(Context016b4560 *context)
{
    const int pass = context->pass678;

    /* 0x10177e7 to 0x101784a */
    Owner00f707b0 *holder = static_cast<Owner00f707b0 *>(owner.get());
    if (!holder || !componentc0 || holder->unknownb0)
        return;
    FUN_013cd810(context, holder, name1e0, pass != 2);

    const Frame016c1128 frame(record7b0.frame);
    const AxisValue01353470 up = axisY(frame.unknown10.xyzw);
    const AxisValue01353470 side = axisX(frame.unknown10.xyzw);
    Vector4 feet[2];
    for (int i = 0; i < 2; ++i) {
        feet[i] = Vector4(record820.frames.at(i).unknown0);
        Float4A &foot = feet[i].floats();
        FUN_0101e3a0(&foot, up, frame.unknown0);
        const Float4A &from = record820.frames.at(i).unknown0;
        Float4A across(foot);
        FUN_0101e3a0(&across, side, frame.unknown0);
        foot.x = from.x + (across.x - foot.x) * _leg_stance_offset;
        foot.y = from.y + (across.y - foot.y) * _leg_stance_offset;
        foot.z = from.z + (across.z - foot.z) * _leg_stance_offset;
    }
}
