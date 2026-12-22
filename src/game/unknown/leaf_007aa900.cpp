/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object00c14000.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016addb8.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rdnode.h"
#include "tlg_game_rigidbodyext.h"

extern const Type00503fb0 *D_5814678; /* derived name: the type registered "CharacterSensorExt" */
extern const Type00503fb0 *D_5946a58; /* derived name: the type registered "RigidBodyExt" */

void FUN_00c14490(Object016b7e70 *object, unsigned index); /* derived name; not traced */
void FUN_013439c0(Float4A *out, const Float4A *first, const Float4A *second); /* derived name */

/* derived name: a joint's placement, brought up to date when it is marked
 * stale (0x7ab108 and 0x7ab200; Object016add18's slot 6 at 0x7a9751) */
static inline const Entry00c14000 &currentPlacement(Object016b7e70 *pose, unsigned joint)
{
    if (pose->marks[joint] & 2) {
        FUN_00c14490(pose, joint);
        pose->marks[joint] &= ~2;
    }
    return pose->entries40[joint];
}

/* derived name: slot 5 of the vtable at 0x16addb8: the constraint started
 * toward what the character's sensor has found, when there is a sensor and
 * a node: the joint the parameter names (or the one it has, or the node's
 * own) placed by the character's rotation, the sensor kept, the collection
 * given the target, then the body, the constraint and the axes as
 * RagdollNodeConstraintDirect's. The two turned positions (0x7ab14c,
 * 0x7ab239) are not read again: only the calls that turn them are left */
// NONMATCHING: 583/727, 3508 bytes for 3506 (round 2234B): the base's instructions, registers and
// frame to 0x7ab38e; there `this` is split once more here (r15, r13, rbx, the node in r15), where
// the base keeps it in r15 and puts the node in r13: the allocator takes the lookup's type (704
// slots) before the unlock's zero (672), the base the other way round
void Object016addb8::slot5(Object016b85e0 *character, Object016b85e0 *, const Float4A &rotation,
                           const Float4A &position, const Float4A &offset, float elapsed)
{
    Mover0059d4e0 *sensor = static_cast<Mover0059d4e0 *>(character->component(D_5814678));
    const Object016b85e0 *ragdollNode = node38.get();
    if (!sensor || !ragdollNode)
        return;
    unknown50 = node38.get()->unknown140;
    move(elapsed, offset);
    const Result013685a0 target = sensor->target(position);
    if (!target.found)
        return;
    if (parameter.get()->TargetBoneName.index) {
        const Skeleton0148a5e0 skeleton = {model.get()};
        jointc8 = skeleton.jointIndex(parameter.get()->TargetBoneName);
    }
    if (jointc8 == -1)
        jointc8 = static_cast<RdNode *>(node38.get())->unknown240;
    const Entry00c14000 &placement = currentPlacement(poseb8, jointc8);
    const Float4A placed =
        FUN_01343bb0(placement.transform.position, rotation) + Vector0077bac0(position);
    Float4A product;
    FUN_013439c0(&product, &rotation, &placement.transform.rotation);
    if (parameter.get()->DistanceFromReferenceBone > 0.0f &&
        parameter.get()->ReferenceBoneName.index) {
        const Skeleton0148a5e0 skeleton = {model.get()};
        const s16 reference = skeleton.jointIndex(parameter.get()->ReferenceBoneName);
        if (reference != -1) {
            const Entry00c14000 &bone = currentPlacement(poseb8, reference);
            const Float4A from =
                FUN_01343bb0(bone.transform.position, rotation) + Vector0077bac0(position);
        }
    }
    held100.set(sensor);
    object110.FUN_002155f0(target);
    object110.FUN_00215b90(product, target.point);
    elapsedTime = 0.0f;
    isActive = 1;
    RigidBodyExt *body = static_cast<RigidBodyExt *>(node38.get()->component(D_5946a58));
    constraint.get()->setBody(0, body);
    Object016b85e0 *node = node38.get();
    Constraint *added = constraint.get();
    D_5938c40->world->lockWrite();
    node->addChild(added);
    D_5938c40->world->unlockWrite();
    FUN_00c55dd0(node48.get(), object110.node38.get()->parent, 0);
    FUN_007a7ef0(product, target.point);
    if (isActive) {
        constraintRagdoll.get()->setTwistAxis0(-FLOAT4_X);
        constraintRagdoll.get()->setPlaneAxis0(-FLOAT4_Y);
        constraintRagdoll.get()->setTwistAxis1(-FLOAT4_X);
        constraintRagdoll.get()->setPlaneAxis1(-FLOAT4_Y);
    }
    FUN_007a86a0();
}
