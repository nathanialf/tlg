/* src/game/unknown/leaf_010ce940.cpp: a point laid on a plane, and the first
 * text of the function that calls it. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_frame.h"
#include "tlg_game_object0140c8d0.h"
#include "tlg_game_record0140c1c0.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_device_thunk.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* FUN_010d4ab0: the point moved along the normal onto the plane through
 * another point; a normal without length leaves it. The normal and the plane's
 * point by reference: the link passes their lanes in xmm0 to xmm5. Never
 * inlined (D106): its calls are calls (0x10cfa21, 0x10cfa64,
 * 0x10d0129). */
static NOINLINE void FUN_010d4ab0(Float4A *point, const Float4A &normal,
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

// NONMATCHING: a first text of the stretches 0x10cf692 to 0x10cf71f, 0x10cf74d to 0x10cf772 and
// 0x10cf7a0 to 0x10cfa64 alone, for the first of the three records the base walks by an index
// (0x10ce9e8); left out are the rest of the function, the second turned vector (+0x150, 0x10cf720),
// FUN_010d21a0's call (0x10cf773), the fourth frame's copy and its difference (0x10cf7d8, 0x10cf959)
// and what reads the two points behind the calls.
// This text is 543 bytes against 12871, 7 of 2105 instructions equal.
/* derived names: where a point fixed to a frame lies behind the plane set off
 * from the second frame along the x axis of the record's rotation, the second
 * and the first frame's positions are laid on a plane across that axis */
void Object0140c8d0::FUN_010ce940()
{
    Record0140c1c0 &record = record10;
    const Frame016c1128 *frame = record.framed8;
    Float4A tested;
    _mm_store_ps(&tested.x, record.unknown140);
    FUN_0134b990(&frame->unknown10.xyzw, &tested);
    const float x = frame->unknown0.x + tested.x;
    const float y = frame->unknown0.y + tested.y;
    const float z = frame->unknown0.z + tested.z;

    Float4A first = record.framesc0[0].unknown0;
    Float4A second = record.framesc0[1].unknown0;
    Float4A axis;
    FUN_01353470(&axis, record.framea0.unknown10.xyzw);

    const float length = record.unknown164;
    const Float4A start(second.x + axis.x * length, second.y + axis.y * length,
                        second.z + axis.z * length, 0.0f);
    const float scale = 1.0f / sqrtf(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);
    const float distance = (x - start.x) * (axis.x * scale) + (y - start.y) * (axis.y * scale) +
                           (z - start.z) * (axis.z * scale);
    if (distance >= 0.0f)
        return;
    const float back = distance * 0.45f - length;
    const Float4A origin(start.x + axis.x * back, start.y + axis.y * back, start.z + axis.z * back,
                         0.0f);
    FUN_010d4ab0(&second, axis, origin);
    FUN_010d4ab0(&first, axis, origin);
}
