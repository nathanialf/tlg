/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_block.h"
#include "tlg_game_joints0148a5e0.h"

Float4A *FUN_0135b050(const Float4A *rotation, Float4A *point); /* derived name */
Float4A *FUN_013cf1d0(Float4A *self, const Float4 &turn);       /* derived name */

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
    void turnByInverse(const Float4A &turn)
    {
        FUN_0135b050(&turn, &position);
        FUN_013cf1d0(&rotation, Float4(-turn.x, -turn.y, -turn.z, turn.w));
    }

    Float4A position; /* +0x0 */
    Float4A rotation; /* +0x10: a quaternion */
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

/* derived name: a block of count transforms from the heap given (the
 * thread's with none), each set to the identity */
void *FUN_00beee10(Owner05943280 *heap, int count, int flags);

/* derived name: the reference pose for the context, worked out in a block
 * of one transform per joint */
Pose01002610 FUN_01002280(Context01002610 *context, Target01002610 *target, void *transforms,
                          float weight);

/* derived names: the source's pose taken into the frame of the context's
 * reference pose: the difference of the positions turned by the inverse of
 * the reference rotation, and the inverse rotation before the source's */
// NONMATCHING: single-unit the release is a call (FUN_00ebf3f0, inlined by the link); in a probe with
// leaf_00ebf3f0.cpp 75/103, size equal, frame and every block the base's (round 1208S, three compiles). Left: the
// holder's target loaded before the weight's test (the base loads it after `mov rdi, [context + 0x258]`, the holder
// in rax and the weight in rcx). Lead: the holder named first and its target read after the weight. A body twin is
// 0x126db30 (its unit's copy of FUN_01002280 is 0x126d7a0), not written.
void FUN_01002610(Pose01002610 *out, const Source01002610 *source,
                  Context01002610 *context) /* derived name */
{
    const Owner01002610 *owner = context->owner;
    Target01002610 *target = owner->holder->target;
    const float weight = owner->weight ? *owner->weight : 0.0f;
    void *transforms = FUN_00beee10(0, FUN_00ca2f80(context->object)->joints.size(), 0);
    Pose01002610 reference = FUN_01002280(context, target, transforms, weight);
    FUN_00ebf3f0(transforms);
    Pose01002610 pose;
    pose.position = Float4A(source->position.x - reference.position.x,
                            source->position.y - reference.position.y,
                            source->position.z - reference.position.z, source->position.w);
    pose.rotation =
        Float4A(source->rotation.x, source->rotation.y, source->rotation.z, source->rotation.w);
    pose.turnByInverse(reference.rotation);
    *out = pose;
}
