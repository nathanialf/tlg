/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c7880.h"
#include "tlg_game_rigidbodyext.h"

extern const Type00503fb0 *D_5946a58; /* derived name: the type registered "RigidBodyExt" */

/* derived name: slot 5 of the vtable at 0x16add68: the constraint started
 * between its node's body and the body of the node's parent, when both nodes
 * are there (the node read before either is tested, 0x7a9bfe, and again
 * once node48 is set): placed, given its two bodies and hung on its node
 * under the world's write lock, then its axes: the plane's back along z,
 * the twist's along y */
void RagdollNodeConstraintParent::slot5(Object016b85e0 *, Object016b85e0 *parent,
                                        const Quaternion &, const Float4A &, const Float4A &offset,
                                        float elapsed)
{
    const Object016b85e0 *ragdollNode = node38.get();
    if (!parent || !ragdollNode)
        return;
    elapsedTime = 0.0f;
    isActive = 1;
    node48.set(parent);
    unknown50 = node38.get()->unknown140.xyzw;
    move(elapsed, offset);
    RigidBodyExt *body = static_cast<RigidBodyExt *>(node38.get()->component(D_5946a58));
    constraint.get()->setBody(0, body);
    RigidBodyExt *parentBody = static_cast<RigidBodyExt *>(node48.get()->component(D_5946a58));
    constraint.get()->setBody(1, parentBody);
    Object016b85e0 *node = node38.get();
    Constraint *added = constraint.get();
    D_5938c40->world->lockWrite();
    node->addChild(added);
    D_5938c40->world->unlockWrite();
    if (isActive) {
        constraintRagdoll.get()->setPlaneAxis0(-FLOAT4_Z);
        constraintRagdoll.get()->setTwistAxis0(FLOAT4_Y);
        constraintRagdoll.get()->setTwistAxis1(-FLOAT4_Y);
        constraintRagdoll.get()->setPlaneAxis1(FLOAT4_Z);
    }
    FUN_007a86a0();
}
