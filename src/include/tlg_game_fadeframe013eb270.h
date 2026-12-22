/* src/include/tlg_game_fadeframe013eb270.h: a node placed at a frame relative
 * to its joint's fade entry (game region; docs/TARGETS.md): what FUN_013eb270
 * (leaf_013ed390.cpp) and FUN_01481080 (leaf_01483110.cpp), the same code but
 * for the class, share. Every name here is derived. */
#ifndef TLG_GAME_FADEFRAME013EB270_H
#define TLG_GAME_FADEFRAME013EB270_H

#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016d3ef8.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_simd.h"

/* derived names: what the link's rig holds: the object whose model has the
 * joints (+0x258) and, per fade entry, the index of its joint (+0x2a0) */
struct Rig013eb270 { /* derived name */
    u8 unknown0[0x258];
    Object016b9108 *object; /* +0x258 */
    u8 unknown260[0x40];
    const int *jointIndices; /* +0x2a0 */
};

/* derived names: a rig and the index of a fade entry in it */
struct Link013eb270 { /* derived name */
    u8 unknown0[0x10];
    Rig013eb270 *rig; /* +0x10 */
    int index;        /* +0x18 */
};

/* derived names: a position and a rotation, four-byte aligned (read with
 * `vmovups`) */
struct Frame013eb270 { /* derived name */
    Float4Data position;
    Float4Data rotation;
};

/* derived names: the fade's target entry of a joint, its position (+0x50)
 * and rotation (+0x60) computed from the model's pose on first use, the
 * entry's int at +0x90 set (func_00fba4b0.cpp's joint()) */
static inline FadeTargetEntry013d2490 &fadeEntry(Object016d3ef8 *fade,
                                                 const int &i) /* derived name */
{
    FadeTarget013d2490 *target = fade->owner->target;
    FadeTargetEntry013d2490 &entry = target->entries[i];
    if (!entry.unknown90) {
        FadeSkeleton013ce2d0 &skeleton = fade->model->skeleton;
        const int index = target->unknown28[i];
        FUN_013ce2d0(&skeleton, &entry.unknown50.unknown0, index, skeleton.poses);
        FUN_013ce660(&skeleton, &entry.unknown50.unknown10, index, skeleton.poses);
        entry.unknown90 = 1;
    }
    return entry;
}

Float4A *FUN_0135b050(const Rotation *rotation, Float4A *point); /* derived name */
Float4A *FUN_013cf1d0(Float4A *self, const Float4A &turn);       /* derived name */

/* derived names: a position and a rotation, 16-byte aligned, turned by the
 * inverse of a rotation: the position through FUN_0135b050, the rotation by
 * the conjugate (leaf_01002610.cpp's Pose01002610) */
struct Pose013eb270 { /* derived name */

    void turnByInverse(const Rotation &turn)
    {
        FUN_0135b050(&turn, &position);
        FUN_013cf1d0(&rotation, Float4A(-turn.xyzw.x, -turn.xyzw.y, -turn.xyzw.z, turn.xyzw.w));
    }

    Float4A position;
    Float4A rotation;
};

/* derived name: a frame copied, its position then taken from an origin, the
 * w kept (offset() of func_00fba4b0.cpp with the frame's rotation beside it:
 * the w and the rotation stored first, 0x13eb3b3, then the differences) */
static inline Pose013eb270 fromOrigin(const Frame013eb270 &frame,
                                      const Float4A &origin) /* derived name */
{
    Pose013eb270 result = {Float4A(frame.position), Float4A(frame.rotation)};
    const float x = frame.position.x - origin.x;
    const float y = frame.position.y - origin.y;
    const float z = frame.position.z - origin.z;
    result.position.x = x;
    result.position.y = y;
    result.position.z = z;
    return result;
}

#endif
