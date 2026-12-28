/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>
#include <new>

#include "tlg_game_constraint.h"
#include "tlg_game_creation.h"
#include "tlg_game_direction.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a96d0.h"
#include "tlg_game_object016a98a8.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016cb1a0.h"
#include "tlg_game_owner006e1870.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: FUN_004294d0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d4650(D_15cb5dd, false);
Name D_57d4654(D_15cb5e6, false);

inline Object016a98a8::Object016a98a8(const Name &name) : Object016c78d0(name)
{
    possibleApproachDistance = FLT_MAX;
    static_cast<Float4A &>(approachOrAttachingDirection) = VECTOR_W;
    approachOrAttachingHeight = FLT_MAX;
    approachOrAttachingDistance = FLT_MAX;
    approachOrAttachingHeightByLiftPa = FLT_MAX;
    approachOrAttachingBaseHeightByLiftPa = FLT_MAX;
    approachOrAttachingAngle = 0.0f;
    approachOrAttachingAngleToHit = 0.0f;
    approachOrAttachingRigidBodyType = -1;
    approachOrAttachingActiveConstraint = 0;
}

/* the record of the class's type, "PlayerAi2SensorExt" (FUN_00423720
 * registers it, 0x427b13), left for Object016b9108's constructor (`mov rax,
 * [0x57d44f0]; mov [0x59458a8], rax` before the constructor's call,
 * 0x4234e0) */
extern Type059458a8 *D_57d44f0;

/* derived name: the creator of Object016a98a8, FUN_00991bf0's shape (the
 * factory FUN_00423720 registers, lea at 0x427af7), in this file for the
 * VECTOR_W its constructor copies: the object's 0x270 bytes allocated, the
 * creation lock taken, the type's record left, and the object constructed
 * in place: the root's constructor (0xcb6310) out of line, the rest inlined
 * (EntityExt's +0x28 and +0x30, SensorExt's members and its entry put in
 * the owner's lists by FUN_007b2080, then the records and the class's own
 * members) */
Object016b9108 *FUN_004233f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a98a8));
    D_59458a4.lock();
    D_59458a8 = D_57d44f0;
    return new (memory) Object016a98a8(name);
}

void Object016a98a8::slot9()
{
    approachDummyTargetName.release();
    possibleApproachDistance = FLT_MAX;
    possibleApproachSubType.release();
    approachOrAttachingHeight = FLT_MAX;
    approachOrAttachingDistance = FLT_MAX;
    static_cast<Float4A &>(approachOrAttachingDirection) = VECTOR_W;
    approachOrAttachingHeightByLiftPa = FLT_MAX;
    approachOrAttachingBaseHeightByLiftPa = FLT_MAX;
    approachOrAttachingAngle = 0.0f;
    approachOrAttachingAngleToHit = 0.0f;
    approachOrAttachingSubType.release();
    approachOrAttachingRigidBodyType = -1;
    approachOrAttachingActiveConstraint = 0;
}

extern Type00503fb0 *D_57d35a8; /* derived name: the type of PlayerAi2Ext */
extern Type00503fb0 *D_57fd498; /* derived name: the type of PlayerPaVariableExt */
extern Type00503fb0 *D_582a300; /* derived name: the type of Ai2InterestObject */
extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_5945c20; /* derived name: the type of ConstraintTargetExt */
extern Type00503fb0 *D_5946a58; /* derived name: the type of RigidBodyExt */

float FUN_0075cee0(const Float4A &rotation, const Float4A &direction); /* derived name */

/* derived name: the interest the player's system links to a node's name, null
 * for no node (the same link and search as FUN_00aba840's) */
static inline const Object00aabe40 *interestOf(const Object016a96d0 *player,
                                               const Object016b85e0 *object)
{
    if (!object)
        return 0;
    const Link00aabe40 *link =
        static_cast<const Links00aabe40 *>(player->interestSystem.get())->find(object->name);
    return link ? findNamed<Object00aabe40>(link->value, D_582a300) : 0;
}

/* FUN_004282a0: slot 11 of the player's sensor: under its lock, unless the
 * rate is under 1e-5, the first record made anew from the player's own
 * component: its interests' names, its stamina and oxygen, the dummy target
 * of the approach, how far the interest it may approach is and of what
 * sub type, then for the one it approaches (or is attached to) the
 * direction, the height, the distance and the angles from the player's node,
 * the rigid body's type, whether its constraint holds, and the heights by
 * the places of a lift */
// NONMATCHING: 3519 bytes for 3567, 193 of 807 instructions equal in place, the base's frame of 0xe8 (round
// 2942D, four texts, in a linked mini). Left: a second test of the interest's node (0x428925 to 0x428a96) and
// the registers from 0x4285e8 on
void Object016a98a8::slot11(float rate) /* derived name */
{
    lock4c.lock();
    if (fabsf(rate) >= 1e-5f) {
        slot9();
        Object016b85e0 *owner = node;
        Object01343880 *component = owner->component(D_57d35a8);
        if (component && isA(component, D_57d35a8)) {
            const Object016a96d0 *player = static_cast<const Object016a96d0 *>(component);
            names = player->names5a8;
            if (player->held578.get()) {
                stamina = player->held578.get()->stamina;
                oxygen = player->held578.get()->oxygen;
            }
            if (names.isApproachDummy) {
                const Object016a9698 *approach = player->held588.get();
                const unsigned approached = names.approachInterestName.index;
                for (int i = 0; i < 6; ++i) {
                    const Object016b9108 *entity = approach->unknown28[i].get();
                    if (entity && entity->name.index == approached) {
                        const Object016b9108 *dummy = approach->unknown58[i].get();
                        if (dummy)
                            approachDummyTargetName = dummy->name;
                        break;
                    }
                }
            }
            if (names.possibleApproachInterestName.index) {
                const Object016b85e0 *possible =
                    findNamed<Object016b85e0>(names.possibleApproachInterestName, D_5939080);
                const Object00aabe40 *interest = interestOf(player, possible);
                const GameObjectExt *ext =
                    interest ? Ref00503fb0<GameObjectExt>(interest->gameObjectExt).get() : 0;
                if (ext) {
                    possibleApproachDistance = lengthOf(possible->unknown120 - owner->unknown120);
                    possibleApproachSubType = ext->name58;
                }
            }
            const Name name(names.approachInterestName.index ? names.approachInterestName
                                                             : names.attachingInterestName);
            if (name.index) {
                Object016b85e0 *target = findNamed<Object016b85e0>(name, D_5939080);
                const Object00aabe40 *interest = interestOf(player, target);
                const GameObjectExt *ext =
                    interest ? Ref00503fb0<GameObjectExt>(interest->gameObjectExt).get() : 0;
                if (target) {
                    const RigidBodyExt *body =
                        static_cast<const RigidBodyExt *>(target->component(D_5946a58));
                    const ConstraintTargetExt *held =
                        static_cast<const ConstraintTargetExt *>(target->component(D_5945c20));
                    const Constraint *constraint = held ? held->constraint : 0;
                    if (interest && ext) {
                        const Float4A difference = target->unknown120 - owner->unknown120;
                        Float4A direction(difference);
                        const Float4A unit = normalized(difference);
                        direction.x = unit.x;
                        direction.y = unit.y;
                        direction.z = unit.z;
                        approachOrAttachingDistance = lengthOf(difference);
                        approachOrAttachingHeight = difference.y;
                        approachOrAttachingAngle =
                            FUN_0075cee0(owner->unknown140.xyzw, frontOf(target->unknown140.xyzw));
                        approachOrAttachingAngleToHit = FUN_0075cee0(
                            owner->unknown140.xyzw,
                            Float4A(-direction.x, -direction.y, -direction.z, direction.w));
                        static_cast<Float4A &>(approachOrAttachingDirection) = direction;
                        approachOrAttachingSubType = ext->name58;
                        if (body)
                            approachOrAttachingRigidBodyType = body->unknownac;
                        if (constraint)
                            approachOrAttachingActiveConstraint =
                                constraint->bodyA() && constraint->active && constraint->bodyB() &&
                                constraint->bodyA()->active && constraint->bodyB()->active;
                        const Object016abb00 *variables = static_cast<const Object016abb00 *>(
                            static_cast<const Object016b9108 *>(owner->component(D_57fd498)));
                        if (variables) {
                            const Lift016abb00 &lift = variables->unknown1d60;
                            if (lift.liftPosUpdated) {
                                approachOrAttachingHeightByLiftPa =
                                    (lift.liftPosLf.y + lift.liftPosRt.y) * 0.5f -
                                    owner->unknown120.y;
                                approachOrAttachingBaseHeightByLiftPa =
                                    (lift.liftBasePosLf.y + lift.liftBasePosRt.y) * 0.5f -
                                    owner->unknown120.y;
                            } else {
                                approachOrAttachingHeightByLiftPa = approachOrAttachingHeight;
                                approachOrAttachingBaseHeightByLiftPa = approachOrAttachingHeight;
                            }
                        }
                    }
                }
            }
        }
    }
    lock4c.unlock();
}
