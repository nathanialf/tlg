/* the placing of a key track's frames, in line in slot 4 of the classes of
 * tlg_game_object016d7a28.h and tlg_game_object016d4d28.h (FUN_013f6030,
 * FUN_013ef880 and their copies) */
#ifndef TLG_GAME_PLACEFRAME_H
#define TLG_GAME_PLACEFRAME_H

#include "tlg_libc.h"
#include "tlg_game_frame.h"
#include "tlg_game_rotation.h"

void FUN_00616e70(Float4A *q, const Float4A *r); /* derived name; leaf_00616e70.cpp */

/* derived name: the length of a frame's position */
inline float length(const Float4A &v) /* derived name */
{
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

/* derived name: a frame given in its parent's space placed by it: the
 * position turned by the parent's rotation and added to its position, the
 * rotation multiplied onto the parent's. The frames are read as plain
 * floats, lane by lane: the parent goes to the placed frame's slot and to a
 * spill as one 32-byte vector (`vmovups ymm0, [rdi+0x60]` at 0x13f0bd8 of
 * FUN_013f0930), its lanes taken back after the call */
inline void place(Frame016c1128 &frame, const Frame016c1128 &under,
                  const Frame016c1128 &local) /* derived name */
{
    Float4A offset;
    const Frame016c1128 parent(static_cast<const Float4Data &>(under.unknown0),
                               static_cast<const Float4Data &>(under.unknown10.xyzw));
    Frame016c1128 placed(static_cast<const Float4Data &>(parent.unknown0),
                         static_cast<const Float4Data &>(parent.unknown10.xyzw));
    offset = static_cast<const Float4Data &>(local.unknown0);
    FUN_0134b990(&placed.unknown10.xyzw, &offset);
    const float x = parent.unknown0.x + offset.x;
    const float y = parent.unknown0.y + offset.y;
    const float z = parent.unknown0.z + offset.z;
    placed.unknown0.x = x;
    placed.unknown0.y = y;
    placed.unknown0.z = z;
    FUN_00616e70(&placed.unknown10.xyzw, &local.unknown10.xyzw);
    frame = Frame016c1128(static_cast<const Float4Data &>(placed.unknown0),
                          static_cast<const Float4Data &>(placed.unknown10.xyzw));
}

#endif
