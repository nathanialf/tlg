/* the taking of a frame into its parent's space by the parent's two parts,
 * in line in slot 1 of the track classes whose keys end in 0 under 1 and 1
 * under frame60 (FUN_013f03c0 and its ten copies) */
#ifndef TLG_GAME_LOCALFRAME_H
#define TLG_GAME_LOCALFRAME_H

#include "tlg_game_object016d4d28.h" /* FUN_0135b050 */
#include "tlg_game_rotation.h"

/* derived name: a frame with its position made relative to a point: the
 * frame's two vectors read as plain floats, lane by lane, then x, y and z
 * less the point's */
inline Frame016c1128 offsetFrom(const Frame016c1128 &frame,
                                const Float4A &origin) /* derived name */
{
    Frame016c1128 offset(static_cast<const Float4Data &>(frame.unknown0),
                         static_cast<const Float4Data &>(frame.unknown10.xyzw));
    const Float4 point(origin);
    offset.unknown0.x -= point.x;
    offset.unknown0.y -= point.y;
    offset.unknown0.z -= point.z;
    return offset;
}

/* derived name: a frame, its position already made relative to its parent's,
 * turned back by the parent's rotation: the position by the rotation, the
 * rotation by its conjugate */
inline Frame016c1128 underRotation(Frame016c1128 frame, const Quaternion &parent) /* derived name */
{
    FUN_0135b050(&parent, &frame.unknown0);
    FUN_013cf1d0(&frame.unknown10.xyzw,
                 Float4A(-parent.xyzw.x, -parent.xyzw.y, -parent.xyzw.z, parent.xyzw.w));
    return frame;
}

/* derived name: a frame taken into the space of the one it hangs from: its
 * position less the parent's and turned back by the parent's rotation, its
 * rotation behind that one's conjugate (0x13f4d83 to 0x13f4ed9; again
 * 0x1486223 in FUN_01485df0 and 0x144bde9 in FUN_0144bdb0) */
Frame016c1128 localOf(const Frame016c1128 &frame, const Frame016c1128 &parent); /* derived name */

#endif
