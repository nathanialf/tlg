/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c7880.h"
#include "tlg_game_rigidbodyext.h"

extern const Type00503fb0 *D_5814678; /* derived name: the type registered "CharacterSensorExt" */
extern const Type00503fb0 *D_5946a58; /* derived name: the type registered "RigidBodyExt" */

/* derived name: slot 5 of the vtable at 0x16ade08: the constraint started
 * between its node's body and the one the character's sensor holds (none
 * while the sensor's flag is not set), when there is a sensor and a node;
 * the node's parent kept, the rest as RagdollNodeConstraintParent's with
 * axes of its own */
// NONMATCHING: 223/256, 1210 bytes as the base (round 2234B): every instruction and its order are the
// base's; `this` is in r15 and `offset` in r14 here, the other way round in the base (0x7abe66,
// 0x7abe69), and the node of the second lookup follows `offset`. The allocator takes `offset` before
// the exchange's old value by 96 slots; leaf_007aa900.cpp's note is the same question
void RagdollNodeConstraintDirect::slot5(Object016b85e0 *character, Object016b85e0 *,
                                        const Quaternion &, const Float4A &, const Float4A &offset,
                                        float elapsed)
{
    Mover0059d4e0 *sensor = static_cast<Mover0059d4e0 *>(character->component(D_5814678));
    const Object016b85e0 *ragdollNode = node38.get();
    if (!sensor || !ragdollNode)
        return;
    elapsedTime = 0.0f;
    isActive = 1;
    unknown50 = node38.get()->unknown140.xyzw;
    move(elapsed, offset);
    RigidBodyExt *body = static_cast<RigidBodyExt *>(node38.get()->component(D_5946a58));
    constraint.get()->setBody(0, body);
    RigidBodyExt *held = 0;
    if (sensor->unknown2370.unknown0)
        held = static_cast<RigidBodyExt *>(sensor->unknown2370.held10.get());
    constraint.get()->setBody(1, held);
    node48.set(node38.get()->parent);
    Object016b85e0 *node = node38.get();
    Constraint *added = constraint.get();
    D_5938c40->world->lockWrite();
    node->addChild(added);
    D_5938c40->world->unlockWrite();
    if (isActive) {
        constraintRagdoll.get()->setTwistAxis0(FLOAT4_X);
        constraintRagdoll.get()->setPlaneAxis0(FLOAT4_Y);
        constraintRagdoll.get()->setTwistAxis1(FLOAT4_Z);
        constraintRagdoll.get()->setPlaneAxis1(-FLOAT4_X);
    }
    FUN_007a86a0();
}
