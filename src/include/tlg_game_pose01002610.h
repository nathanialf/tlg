/* src/include/tlg_game_pose01002610.h: a pose taken into the frame of a
 * reference pose, two functions of one shape, each beside its own copy of
 * the function that works the reference out (FUN_01002610 and FUN_01002280,
 * FUN_0126db30 and FUN_0126d7a0; game region, docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_POSE01002610_H
#define TLG_GAME_POSE01002610_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_block.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object00c14000.h"

Float4A *FUN_0135b050(const Quaternion *rotation, Float4A *point); /* derived name */
Float4A *FUN_013cf1d0(Float4A *self, const Float4A &turn);         /* derived name */

/* derived names: a position and a rotation, 16-byte aligned (the result of
 * FUN_01002280 and the pose FUN_01002610 writes) */
struct Pose01002610 { /* derived name */

    Pose01002610() {}

    /* from a position and a rotation read as plain floats, lane by lane: the
     * position's w and the rotation's first three one run (0x10026d7), its w
     * after it (0x100270f), as Frame016c1128's (tlg_game_frame.h) */
    Pose01002610(const Float4Data &position_, const Float4Data &rotation_)
        : position(position_), rotation(rotation_)
    {
    }

    /* derived name: the pose taken into the frame of another: the position
     * from the other's (the three differences made before any is stored,
     * 0x10026fb to 0x1002705), turned by the inverse of its rotation
     * (FUN_0135b050), and the rotation by the conjugate before it */
    void takeInto(const Pose01002610 &frame)
    {
        const float x = position.x - frame.position.x;
        const float y = position.y - frame.position.y;
        const float z = position.z - frame.position.z;
        position.x = x;
        position.y = y;
        position.z = z;
        FUN_0135b050(&frame.rotation, &position);
        const Float4A &turn = frame.rotation.xyzw;
        FUN_013cf1d0(&rotation.xyzw, Float4A(-turn.x, -turn.y, -turn.z, turn.w));
    }

    /* derived name: both set from vectors held whole: the two are read
     * before either is stored (0x100276e, 0x1002773) */
    void set(Vec4 position_, Vec4 rotation_)
    {
        _mm_store_ps(&position.x, position_);
        _mm_store_ps(&rotation.xyzw.x, rotation_);
    }

    Float4A position;    /* +0x0 */
    Quaternion rotation; /* +0x10: a quaternion */
};

/* derived names: a pose kept four-byte aligned at +0x10 of the object
 * FUN_01002610 is given (read with `vmovups`) */
struct Source01002610 { /* derived name */
    u8 unknown0[0x10];
    Float4Data position; /* +0x10 */
    Float4Data rotation; /* +0x20 */
};

struct Target01002610; /* derived name: what FUN_01002280 is given from +0x60 of the holder */

struct Holder01002610 { /* derived name */
    u8 unknown0[0x60];
    Target01002610 *target; /* +0x60 */
};

struct Owner01002610 { /* derived name */
    u8 unknown0[0x380];
    Holder01002610 *holder; /* +0x380 */
    const float *weight;    /* +0x388: none reads as 0 */
};

/* derived names: the context of the two calls: an owner at +0x60 and the
 * object whose model counts the joints at +0x258 */
struct Context01002610 { /* derived name */
    u8 unknown0[0x60];
    Owner01002610 *owner; /* +0x60 */
    u8 unknown68[0x1f0];
    Object016b9108 *object; /* +0x258 */
};

#endif
