/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_findnode.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object0139d760.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_physicsshape.h"
#include "tlg_game_rdnode.h"
#include "tlg_game_record0136a480.h"
#include "tlg_game_rigidbodyext.h"

extern Type00503fb0 *D_59473c0; /* derived name: the type of a node that is drawn (regs: RdNode) */
extern Type00503fb0 *D_5946a58; /* derived name: the body's type */

/* derived names: the wind on a character: while the step says so, each of the children its
 * parameters name (+0x1c90) that has a body in motion is given a request of its even share of the
 * wind, at the body's centre of mass. The receiver of the wind is the component, named at +0x26cc,
 * of the joint the fall's points move with; it is kept once found. */
// NONMATCHING: 1432 of 1448 bytes, 321 of 344 instructions in place, all 334 the base's but for one
// register (round 2808S, a mini with joints.cpp, 5 compiles): the address of the count of the
// receiver let go is r12 in the base (0x728763, 0x72876c, 0x728799, 0x72879f), r14 here; the other
// bytes are the alignment behind it. The same register with the found component made the receiver
// by an if, with the receiver kept in a local, and with the look-up by name as a member of the node
void FUN_00728510(Object016ac7c8 *self, Pose0077bac0 *step) /* derived name */
{
    if (!step->unknown58 || !step->unknown58->unknown178)
        return;
    const unsigned count = self->WindImpulseReceiveRdNodeNames.size();
    if (!count)
        return;
    if (!self->windReceiver.get()) {
        if (!step->skeleton.model)
            return;
        const s16 index = step->skeleton.jointIndex(self->fallJoint);
        if (index < 0)
            return;
        Joint0148a5e0 *joint = step->skeleton.model->jointAt(index);
        if (!joint)
            return;
        joint->lockRead();
        Object016b9108 *found = 0;
        for (const Ref00503fb0<Object016b9108> *component = joint->components.begin(),
                                               *end = component + joint->components.size();
             component != end; ++component) {
            if (component->get()->name == self->windReceiverName) {
                found = component->get();
                break;
            }
        }
        joint->unlockRead();
        self->windReceiver.set(
            static_cast<Object016bab08 *>(found && found->isKindOf(D_598a008) ? found : 0));
        if (!self->windReceiver.get())
            return;
    }
    const Float4 direction = self->windReceiver.get()->readDirection();
    const float strength = self->windReceiver.get()->readStrength();
    const float share = 1.0f / count;
    const Float4A push(strength * direction.x * share, strength * direction.y * share,
                       strength * direction.z * share, direction.w);
    for (unsigned i = 0; i < count; ++i) {
        Object016b85e0 *child =
            findChildNode(self->WindImpulseReceiveRdNodeNames.at(i), step->node28);
        if (!child || !child->isKindOf(D_59473c0))
            continue;
        RigidBodyExt *body = static_cast<RigidBodyExt *>(child->component(D_5946a58));
        if (!body)
            continue;
        Float4 centre(body->node->unknown120);
        if (PhysicsShape *shape = body->PhysicsShape.get()) {
            const Float4 &offset = shape->centerOfMassOffset;
            centre =
                Float4(centre.x + offset.x, centre.y + offset.y, centre.z + offset.z, centre.w);
        }
        if (body->unknownac == 3) {
            Record0136a480 request;
            request.unknown0 = body;
            request.unknown20 = Float4A(centre);
            request.unknown10 = body->node->unknown140.xyzw;
            request.unknown30 = push;
            request.unknown40 = 2;
            request.unknown44 = 1;
            self->limits.arrayb0.add(request);
        }
    }
}
