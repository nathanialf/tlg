/* src/include/tlg_game_framevalues.h: two frames made of others and handed back by value, as func_0113d440.cpp and
 * func_01046bb0.cpp take them (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FRAMEVALUES_H
#define TLG_GAME_FRAMEVALUES_H

#include "tlg_game_frame.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_joint013eb0a0.h"

Float4A *FUN_0135b050(const Quaternion *rotation, Float4A *point); /* derived name */

/* derived name: a frame between two, handed back by value. FUN_00f861d0 itself writes through its first parameter and hands
 * nothing back (rax is not set at its return, 0xf865b5). INFERRED from the slots: the two frames made so (0x1131643,
 * 0x11316f6) stand each in a slot that nothing else in followTarget() takes (-0x270, -0x3d0), as a call's value does and
 * a local, whose slot is taken again, does not (-0x250 at 0x1133061). The same is seen at 0x10d07d9, 0x10d0825, 0x10d0871
 * (FUN_010ce940) and 0x119d21b to 0x119d30b (FUN_0119aa00): blends one after another, each in a slot of its own */
static inline JointFrame013eb0a0 blend(const Frame016c1128 &from, const Frame016c1128 &to,
                                       float weight)
{
    JointFrame013eb0a0 frame;
    FUN_00f861d0(frame, from, to, weight);
    return frame;
}

/* derived name: a frame taken into its parent's space: the position less
 * the parent's, turned back by the parent's rotation, and the rotation
 * turned by the parent's conjugate (FUN_01430f20 and FUN_01451430, a
 * frame's copy changed in place: `vmovaps`, then x, y and z read from it,
 * 0x1430f74, 0x1451470; in line in FUN_0112bcd0 too, 0x1130732 to 0x11307f7) */
inline Frame016c1128 toParentSpace(const Frame016c1128 &frame,
                                   const Frame016c1128 &parent) /* derived name */
{
    Frame016c1128 local(frame);
    local.unknown0 =
        Float4A(local.unknown0.x - parent.unknown0.x, local.unknown0.y - parent.unknown0.y,
                local.unknown0.z - parent.unknown0.z, local.unknown0.w);
    FUN_0135b050(&parent.unknown10, &local.unknown0);
    FUN_013cf1d0(&local.unknown10.xyzw, Float4A(-parent.unknown10.xyzw.x, -parent.unknown10.xyzw.y,
                                                -parent.unknown10.xyzw.z, parent.unknown10.xyzw.w));
    return local;
}

#endif
