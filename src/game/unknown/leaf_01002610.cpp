/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_block.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object00c14000.h"

Float4A *FUN_0135b050(const Rotation *rotation, Float4A *point); /* derived name */
Float4A *FUN_013cf1d0(Float4A *self, const Float4A &turn);       /* derived name */

/* derived names: a position and a rotation, 16-byte aligned (the result of
 * FUN_01002280 and the pose FUN_01002610 writes) */
struct Pose01002610 { /* derived name */

    Pose01002610 &operator=(const Pose01002610 &other)
    {
        position = other.position;
        rotation = other.rotation;
        return *this;
    }

    /* derived name: the pose turned by the inverse of a rotation: the
     * position through FUN_0135b050, the rotation by the conjugate before it */
    void turnByInverse(const Rotation &turn)
    {
        FUN_0135b050(&turn, &position);
        FUN_013cf1d0(&rotation.xyzw,
                     Float4A(-turn.xyzw.x, -turn.xyzw.y, -turn.xyzw.z, turn.xyzw.w));
    }

    Float4A position;  /* +0x0 */
    Rotation rotation; /* +0x10: a quaternion */
};

/* derived names: a pose kept four-byte aligned at +0x10 of the object
 * FUN_01002610 is given (read with `vmovups`) */
struct Source01002610 { /* derived name */
    u8 unknown0[0x10];
    Float4 position; /* +0x10 */
    Float4 rotation; /* +0x20 */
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

/* derived name: the reference pose for the context, worked out in a block
 * of one transform per joint */
Pose01002610 FUN_01002280(Context01002610 *context, Target01002610 *target, void *transforms,
                          float weight);

/* derived names: the source's pose taken into the frame of the context's
 * reference pose: the difference of the positions turned by the inverse of
 * the reference rotation, and the inverse rotation before the source's */
// NONMATCHING: single-unit the release is a call (FUN_00ebf3f0, inlined by the link); in a probe with
// leaf_00ebf3f0.cpp 83/103, size equal, frame and every block the base's (round 1208S, three compiles; round
// 1565S: the holder read first and its target after the weight gives the base's entry, 75 -> 83). Left: (1) the
// source's w and rotation (20 bytes from +0x1c, one vmovups and a dword) are loaded by the base before the
// position's x, y, z (`vmovups xmm3, [r15+0x1c]` at 0x10026d7) and stored after the differences; here loaded and
// stored together after them; (2) `*out = pose`: the base loads both halves before either store. Pose's implicit
// assignment (a memcpy) gives one ymm copy (400 bytes; measured 1565S), so the member-wise operator= stays. Round
// 1569S (1 compile): operator= through a setter taking both Float4A by value (cookbook 1564C's loads-first form) reads
// both halves first, but Float4A's lane-by-lane copy constructor makes the temporaries integer lanes (GVN's i64
// widening: `mov rdx, [..]; mov [r14+0x10], edx; shr rdx, 32`, 450 bytes): taken back. Lead for (1), a hypothesis: the
// IR has the <4 x i32> load after the x, y, z stores; the base needs the w and rotation reads before x, y, z.
// A body
// twin is 0x126db30 (its unit's copy of FUN_01002280 is 0x126d7a0), not written.
void FUN_01002610(Pose01002610 *out, const Source01002610 *source,
                  Context01002610 *context) /* derived name */
{
    const Owner01002610 *owner = context->owner;
    const Holder01002610 *holder = owner->holder;
    const float weight = owner->weight ? *owner->weight : 0.0f;
    Target01002610 *target = holder->target;
    void *transforms = FUN_00beee10(0, FUN_00ca2f80(context->object)->joints.size(), 0);
    Pose01002610 reference = FUN_01002280(context, target, transforms, weight);
    FUN_00ebf3f0(transforms);
    Pose01002610 pose;
    pose.position = Float4A(source->position.x - reference.position.x,
                            source->position.y - reference.position.y,
                            source->position.z - reference.position.z, source->position.w);
    pose.rotation =
        Rotation(source->rotation.x, source->rotation.y, source->rotation.z, source->rotation.w);
    pose.turnByInverse(reference.rotation);
    *out = pose;
}
