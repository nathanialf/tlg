/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_bhvnode.h"
#include "tlg_game_bodyparams00726d00.h"
#include "tlg_game_direction.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016cb958.h"
#include "tlg_game_object016cb9c8.h"
#include "tlg_game_physicsshape.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_rotation.h"
#include "tlg_game_transform00c14000.h"
#include "tlg_math.h"
#include "tlg_types.h"

extern const Type00503fb0 *D_5946a58; /* RigidBodyExt's registered type */

/* derived name: the parameters a joint's name names in a list, null for none or without a list
 * (two sites, 0x72e1eb to 0x72e217 and 0x72e230 to 0x72e265). The name's index is read once for both
 * (0x72e19e) */
static inline const Object016cb958 *paramNamed(const Object016b9108 *list, unsigned name)
{
    if (list) {
        const Array01343a80<Ref00503fb0<Object016b9108>> &params =
            static_cast<const Object016cb9c8 *>(list)->record28;
        for (unsigned i = 0; i < params.size(); ++i) {
            const Object016cb958 *param = static_cast<const Object016cb958 *>(params.at(i).get());
            if (param->name74.index == name)
                return param;
        }
    }
    return 0;
}

/* derived name: the bodies that stand for the character's joints in its impacts, one for each joint
 * named in MultiImpactRigidBodyJointNames, carried with the step. The table of the bodies and the
 * joints is made again where its size is not the names'. Then each body's node is put where the
 * joint stands at rest, turned and placed as the character is; the body is switched on, or off where
 * the step leaves it out (bit 10 of +0xae4); it is given the velocity that takes it to the joint's
 * place in the animation at the step's end, and the mass, the inertia and the capsule of its
 * parameters: those of its name in `byName`, else in the clip's list, else in the character's own.
 * Its caller is FUN_00719c40 (0x71e5f3). */
// NONMATCHING: 4932 bytes for 4932 in a mini of 432 units, 987 instructions for 985, 867 of them
// aligned; written whole. Left: in the first loop the joint's index and the counter are in each
// other's place (0x72d6e2, 0x72d76f, 0x72d776); 0x72d4a7 to 0x72d4aa; slots of the frame.
void FUN_0072d3d0(Object016ac7c8 *self, Start00774760 *step,
                  NameTable<BodyParams00726d00, 16> *byName)
{
    CommandQueue05938c40 *queue = D_5938c40->queue;
    const float time = step->unknown4;
    const Quaternion turn = product(step->rotationd0, self->rotDelta);
    const unsigned count = self->MultiImpactRigidBodyJointNames.size();
    if (!count || !self->entitiesec0.size() || count != self->entitiesec0.size())
        return;

    const Float4A move = self->posDelta;
    const Float4A start = step->pointe0;
    const CustomAnimationClip *clip = step->unknown50;
    /* the clip's first association (0x72d4a1 to 0x72d4c1) */
    const PhysicsAssociationData *association = clip && clip->physicsAssociationDatas.size()
                                                    ? clip->physicsAssociationDatas.at(0).get()
                                                    : 0;
    const Skeleton0148a5e0 skeleton = step->skeleton;
    const Entry00c14000 *transforms = step->transforms;
    /* the bodies are given a velocity only where the snooper asks for none of it, now and the time
     * before (0x72d4e6 to 0x72d529) */
    const bool isCarried = time > 0.0f && !self->unknownb6c && !self->unknownb68;
    if (!transforms)
        return;

    if (count != self->impactBodies.size()) {
        self->impactBodies.clear();
        for (unsigned i = 0; i < count; ++i) {
            const s16 index = skeleton.jointIndex(self->MultiImpactRigidBodyJointNames.at(i));
            Joint0148a5e0 *joint = skeleton.model->joints.at(index).get();
            const ImpactBody0072d3d0 body = {
                {AtomicRef0045c470<RigidBodyExt>(static_cast<RigidBodyExt *>(
                     self->entitiesec0.at(i).get()->componentInLine(D_5946a58))),
                 AtomicRef0045c470<Joint0148a5e0>(joint)},
                index};
            const Name &name = self->MultiImpactRigidBodyJointNames.at(i);
            self->impactBodies.setCopy<const ImpactBody0072d3d0 &>(name, name.index, body);
        }
    }

    for (unsigned i = 0; i < count; ++i) {
        /* the node read ahead of the search (0x72dc04, 0x72dc0b) */
        Object016b85e0 *node = self->entitiesec0.at(i).get();
        const ImpactBodyEntry0072d3d0 *entry =
            self->impactBodies.find(self->MultiImpactRigidBodyJointNames.at(i).index);
        if (!entry || !node)
            continue;
        RigidBodyExt *body = entry->value.objects.body.get();
        if (!body)
            continue;
        const Joint0148a5e0 *joint = entry->value.objects.joint.get();
        const int index = entry->value.index; /* read ahead of the turns (0x72dc57) */

        /* the address formed ahead of the first turn (0x72dc5f), kept for the product and for the
         * capsule's middle (0x72dc9f, 0x72de12) */
        const Float4A &restRotation = joint->rootRotation.xyzw; /* derived name */
        const Float4A place =
            turnedPoint(joint->rootPosition, step->rotationd0.xyzw) + step->pointe0;
        const Float4A rotation = product(step->rotationd0.xyzw, restRotation);
        /* the joint's place in the animation, found behind the two turns (0x72dcf4 to 0x72dd07) */
        const Transform00c14000 &posed = transforms[index].transform;
        const Quaternion nextRotation = product(turn, posed.rotation);
        node->setPosition(place);
        node->setRotation(rotation);
        node->FUN_00c59010();

        if (self->leftOut & 0x400) {
            if (body->active)
                body->setActive(0);
            continue;
        }
        if (!body->active)
            body->setActive(1);

        /* the capsule's middle at the joint, at rest and in the animation, each then turned as the
         * character is now and at the step's end */
        PhysicsShapeCapsule *capsule = static_cast<PhysicsShapeCapsule *>(body->PhysicsShape.get());
        const Float4Data &lanes = capsule->translation;
        const Float4A middle(lanes);
        const Float4A atRest = turnedPoint(middle, restRotation) + joint->rootPosition;
        const Float4A atPose = turnedPoint(middle, posed.rotation.xyzw) + posed.position;
        /* what the capsule's middle is to move: the way from the step's place to its end, with the turn
         * about the character's own place taken out and the next one put in (the place read behind the
         * first turn, 0x72df37, the second's lanes ahead of the next product, 0x72df9c) */
        const Float4A before = turnedPoint(atRest, step->rotationd0.xyzw);
        const Float4A moved = start + move - step->pointe0 - before;
        const Float4A after = turnedPoint(atPose, turn.xyzw);
        const Float4A way(moved.x + after.x, moved.y + after.y, moved.z + after.z, after.w);
        const Quaternion change =
            product(nextRotation, Quaternion(-rotation.x, -rotation.y, -rotation.z, rotation.w));

        /* none: the constant's words (0x72e140 to 0x72e186) */
        Float4A velocity(VOLUME_ORIGIN);
        Float4A angularVelocity(VOLUME_ORIGIN);
        if (isCarried) {
            const float rate = 1.0f / time;
            velocity = rate * way;
            angularVelocity = (rate * 0.017453292f) * anglesOf(change.xyzw);
        }

        const unsigned name = self->MultiImpactRigidBodyJointNames.at(i).index;
        const Object016cb958 *param = 0;
        if (const BodyParams00726d00 *given = byName->find(name)) {
            param = given->value;
        } else {
            param = paramNamed(FUN_0072d250(self, clip, association), name);
            if (!param)
                param = paramNamed(
                    FUN_0072d250(self, clip, self->DefaultPhysicsAssociationData.get()), name);
        }

        capsule = static_cast<PhysicsShapeCapsule *>(body->PhysicsShape.get());
        capsule->setHalfHeight(param->ImpactRigidBodyHalfHeight);
        capsule->setRadius(param->ImpactRigidBodyRadius);
        capsule->setRotation(param->ImpactRigidBodyRotation);
        capsule->setTranslation(param->ImpactRigidBodyTranslation);
        body->setMass(param->ImpactRigidBodyMass);
        body->setMaxAngularVelocity(param->ImpactRigidBodyMaxAngularVelocity);
        body->setInverseInertia(param->ImpactRigidBodyInvInertia);
        body->setSelfFilter(self->impactRigidBodyFilterSelf);
        body->setTargetFilter(self->impactRigidBodyFilterTarget);
        body->velocity = velocity;
        body->angularVelocity = angularVelocity;

        Name bodyName;
        bodyName = body->name;
        queue->lock.lock();
        queue->push<Object016cb830>(bodyName);
        queue->lock.unlock();
    }
}

/* derived name: the type of Object016cb9c8 (leaf_007a24b0.cpp) */
extern Type00503fb0 *D_58187d0;

/* derived name: the list of the character's ImpactRigidBodyParams that has the name the association
 * gives, or null */
Object016b9108 *findImpactList(const Object016ac7c8 *self,
                               const PhysicsAssociationData *association)
{
    if (!association)
        return 0;
    const Object016cb9c8 *list = self->ImpactRigidBodyParams.get();
    for (unsigned i = 0; i < list->record28.size(); ++i) {
        Object016b9108 *object = list->record28.at(i).get();
        if (object && object->isKindOf(D_58187d0)) {
            if (association->ImpactParamName == static_cast<Object016cb9c8 *>(object)->name24)
                return object;
        }
    }
    return 0;
}
