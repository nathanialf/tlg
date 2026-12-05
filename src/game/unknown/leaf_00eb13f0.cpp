/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be818.h"

/* derived name: the complete destructor: the kind 0 object's link back to
 * this one cleared, then the reference dropped (the object read again after
 * the store); the base's destructor (leaf_00cef280.cpp) follows. The
 * destructor is the class's key function, so this file emits the vtable. */
// NONMATCHING (FUN_00eb13f0 only): the base ends in Object00cef280's vptr
// store (0xeb1456), the parked class of 0xcef280 (D16: its body is empty
// here); the deleting destructor FUN_00eb1470 drops it before the delete
Object016be818::~Object016be818()
{
    if (kind == 0)
        static_cast<hkpCallbackConstraintMotor *>(motor)->userData0 = 0;
    /* the game's release of a Havok object (tlg_game_referenced.h) */
    reinterpret_cast<Referenced00eaaec0 *>(motor)->removeReference();
}

/* derived name: the callback motor's function (leaf_00e98da0.cpp) */
void FUN_00e98da0(const hkpCallbackConstraintMotor *motor, const MotorInput0017d190 *input,
                  MotorOutput0017d190 *output);

/* FUN_00eb1170: the base links the target; the motor of the target's kind
 * made from the thread's heap, then, with a target, its forces and the
 * parameters of its kind taken from the target (each read through the
 * member again after the forces' store) */
// NONMATCHING: equal in the module, refused by the layout (land817): a relocation into its own read-only data at +0x53
// (the C2 body's constant) is a form the layout does not place yet.
Object016be818::Object016be818(Target00ea8480 *target) : Object00cef280(target), motor(0)
{
    switch (kind) {
    case 0: {
        hkpCallbackConstraintMotor *callback = new hkpCallbackConstraintMotor(
            hkpCallbackConstraintMotor::CALLBACK_MOTOR_TYPE_USER_0, FUN_00e98da0);
        callback->userData0 = reinterpret_cast<hkUlong>(this);
        motor = callback;
        break;
    }
    case 1:
        motor = new hkpPositionConstraintMotor();
        break;
    case 2:
        motor = new hkpSpringDamperConstraintMotor();
        break;
    case 3:
        motor = new hkpVelocityConstraintMotor();
        break;
    }
    if (motor && this->target) {
        Target00ea8480 *source = this->target;
        static_cast<hkpLimitedForceConstraintMotor *>(motor)->setMinMaxForces(source->minForce,
                                                                              source->maxForce);
        switch (source->kind) {
        case 1: {
            hkpPositionConstraintMotor *position = static_cast<hkpPositionConstraintMotor *>(motor);
            position->minForce = source->minForce;
            position->maxForce = source->maxForce;
            position->tau = source->unknown50;
            position->damping = source->unknown54;
            position->proportionalRecoveryVelocity = source->unknown58;
            position->constantRecoveryVelocity = source->unknown5c;
            break;
        }
        case 2: {
            hkpSpringDamperConstraintMotor *spring =
                static_cast<hkpSpringDamperConstraintMotor *>(motor);
            spring->springConstant = source->unknown50;
            spring->springDamping = source->unknown54;
            break;
        }
        case 3: {
            hkpVelocityConstraintMotor *velocity = static_cast<hkpVelocityConstraintMotor *>(motor);
            velocity->tau = source->unknown50;
            velocity->velocityTarget = source->unknown54;
            velocity->useVelocityTargetFromConstraintTargets = source->unknown58 != 0.0f;
            break;
        }
        }
    }
}
