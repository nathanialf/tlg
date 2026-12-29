/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016accb0.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"

extern const Type00503fb0 *D_5946a58; /* RigidBodyExt's registered type */

/* derived names: slot 9 of the vtable at 0x16accb0: when slot 22 allows it, the damping and the greatest
 * angular velocity kept from three members of the body's group are put back into their rigid bodies, each
 * kept value and its member's index then emptied; the constraint at +0x188 lets go of its two bodies and
 * is taken out of its node, both references are emptied, and the body's float at +0xb8 of +0xc00 is put
 * back */
void Object016accb0::slot9(const Start00774760 *)
{
    if (!slot22())
        return;
    const CustomProxyExt *body = unknown68;
    const Group00773aa0 *group = body->chainSensor.pointers.at(unknown10c);
    if (unknown164[2] != -1 && !(unknown154[0] < 0.0f)) {
        Object016b85e0 *member = static_cast<Object016b85e0 *>(group->members[unknown164[2]]);
        static_cast<RigidBodyExt *>(member->component(D_5946a58))->setLinearDamping(unknown154[0]);
        unknown154[0] = -3.40282347e+38f;
        unknown164[2] = -1;
    }
    if (unknown164[3] != -1 && !(unknown154[1] < 0.0f)) {
        Object016b85e0 *member = static_cast<Object016b85e0 *>(group->members[unknown164[3]]);
        static_cast<RigidBodyExt *>(member->component(D_5946a58))->setAngularDamping(unknown154[1]);
        unknown154[1] = -3.40282347e+38f;
        unknown164[3] = -1;
    }
    if (unknown174 != -1 && !(unknown154[2] < 0.0f)) {
        Object016b85e0 *member = static_cast<Object016b85e0 *>(group->members[unknown174]);
        static_cast<RigidBodyExt *>(member->component(D_5946a58))
            ->setMaxAngularVelocity(unknown154[2]);
        unknown154[2] = -3.40282347e+38f;
        unknown174 = -1;
    }
    if (held188.get()) {
        held188.get()->clearBodyA();
        held188.get()->clearBodyB();
        FUN_00c5a160(held188.get());
        held188.clear();
        held180.clear();
        unknown68->bodyc00.get()->setMass(unknown190);
    }
}
