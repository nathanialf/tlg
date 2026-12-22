/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_pose01002610.h"

/* derived name: the reference pose for the context, worked out in a block
 * of one transform per joint; written through the first argument (as
 * FUN_01002280) */
void FUN_0126d7a0(Pose01002610 *out, Context01002610 *context, Target01002610 *target,
                  void *transforms, float weight);

/* derived names: the source's pose taken into the frame of the context's
 * reference pose: the difference of the positions turned by the inverse of
 * the reference rotation, and the inverse rotation before the source's.
 * FUN_01002610 is the same function */
void FUN_0126db30(Pose01002610 *out, const Source01002610 *source,
                  Context01002610 *context) /* derived name */
{
    const Owner01002610 *owner = context->owner;
    const Holder01002610 *holder = owner->holder;
    const float weight = owner->weight ? *owner->weight : 0.0f;
    Target01002610 *target = holder->target;
    void *transforms = FUN_00beee10(0, FUN_00ca2f80(context->object)->joints.size(), 0);
    Pose01002610 reference;
    FUN_0126d7a0(&reference, context, target, transforms, weight);
    FUN_00ebf3f0(transforms);
    Pose01002610 pose(source->position, source->rotation);
    pose.takeInto(reference);
    out->set(pose.position.vector(), pose.rotation.xyzw.vector());
}
