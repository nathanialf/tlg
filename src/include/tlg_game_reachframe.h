/* src/include/tlg_game_reachframe.h: a limb's end frame brought to a target,
 * the steps slot 5 of four track classes takes in line (game region;
 * docs/TARGETS.md): FUN_013e7cf0 and its copies FUN_013f1170, FUN_013f6870
 * and FUN_01487db0, each with its file's own VECTOR_W. The step between the
 * second and the third, holdWithin, is a method of each class (in the four
 * units). Every name here is derived. */
#ifndef TLG_GAME_REACHFRAME_H
#define TLG_GAME_REACHFRAME_H

#include "tlg_game_axis01353470.h"
#include "tlg_game_ease01401530.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_object016d4d28.h"
#include "tlg_game_placeframe.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

const Float4Data &FUN_013d0100(Float4A &result, const void *object,
                               const Float4 &value); /* derived name; leaf_013d0100.cpp */

/* derived name: a frame taken into another's space where it stands: its
 * position less the other's and turned back by the other's rotation, its
 * rotation by the conjugate (0x13e7d4e..0x13e7df2) */
inline void takeUnder(Frame016c1128 &frame, const Frame016c1128 &parent) /* derived name */
{
    const float x = frame.unknown0.x - parent.unknown0.x;
    const float y = frame.unknown0.y - parent.unknown0.y;
    const float z = frame.unknown0.z - parent.unknown0.z;
    frame.unknown0.x = x;
    frame.unknown0.y = y;
    frame.unknown0.z = z;
    FUN_0135b050(&parent.unknown10, &frame.unknown0);
    FUN_013cf1d0(&frame.unknown10.xyzw, Float4A(-parent.unknown10.xyzw.x, -parent.unknown10.xyzw.y,
                                                -parent.unknown10.xyzw.z, parent.unknown10.xyzw.w));
}

/* derived name: a frame's rotation turned so that its x axis points at a
 * point, by the turn FUN_013d0100 finds from the axis to the direction
 * (0x13e80ae..0x13e8197) */
inline void aimAt(Frame016c1128 &frame, Float4A point) /* derived name */
{
    Float4 along;
    setAxis(along, axisX(frame.unknown10.xyzw));
    const Float4 toward = direction(Float4(frame.unknown0), point);
    Float4A turn;
    _mm_store_ps(&turn.x, VECTOR_W.v);
    FUN_013d0100(turn, &along, toward);
    FUN_013cf1d0(&frame.unknown10.xyzw, turn);
}

/* derived name: place (tlg_game_placeframe.h) with the placed frame assigned
 * whole, two aligned vector moves (0x13e8225..0x13e823d) */
inline void placeWhole(Frame016c1128 &frame, const Frame016c1128 &under,
                       const Frame016c1128 &local) /* derived name */
{
    Float4A offset;
    const Frame016c1128 parent(static_cast<const Float4Data &>(under.unknown0),
                               static_cast<const Float4Data &>(under.unknown10.xyzw));
    Frame016c1128 placed(static_cast<const Float4Data &>(parent.unknown0),
                         static_cast<const Float4Data &>(parent.unknown10.xyzw));
    Float4A &rotation = placed.unknown10.xyzw;
    offset = static_cast<const Float4Data &>(local.unknown0);
    FUN_0134b990(&rotation, &offset);
    const float x = parent.unknown0.x + offset.x;
    const float y = parent.unknown0.y + offset.y;
    const float z = parent.unknown0.z + offset.z;
    placed.unknown0.x = x;
    placed.unknown0.y = y;
    placed.unknown0.z = z;
    FUN_00616e70(&rotation, &local.unknown10.xyzw);
    frame.unknown0 = placed.unknown0;
    frame.unknown10.xyzw = rotation;
}

#endif
