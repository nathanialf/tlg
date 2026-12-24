/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

void hknpVehicleInstance::FUN_001629e0()
{
    const hknpBody &chassis = world->bodyManager.bodies[bodyId.value];
    hknpMotion &chassisMotion = world->motionManager.motions[chassis.motionId];
    if (!data->alreadyInitialised) {
        data->FUN_0006e0a0(suspension->wheelParams, chassis.transform, chassisMotion);
    }

    const Vec4 unitInertia =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(hkMath::quadFabs(data->chassisOrientation.col0),
                                         _mm_set1_ps(data->chassisUnitInertiaYaw)),
                              _mm_mul_ps(hkMath::quadFabs(data->chassisOrientation.col1),
                                         _mm_set1_ps(data->chassisUnitInertiaRoll))),
                   _mm_mul_ps(hkMath::quadFabs(data->chassisOrientation.col2),
                              _mm_set1_ps(data->chassisUnitInertiaPitch)));
    const Vec4 chassisMass =
        simdReciprocalOrZero(broadcast<3>(loadHalves(chassisMotion.inverseInertia)));
    const Vec4 inertia = _mm_mul_ps(unitInertia, chassisMass);
    chassisMotion.inverseInertia[0].setReal(1.0f / inertia[0]);
    chassisMotion.inverseInertia[1].setReal(1.0f / inertia[1]);
    chassisMotion.inverseInertia[2].setReal(1.0f / inertia[2]);
    /* The mass read back from the packed values and set again (0x162b12). */
    const Vec4 mass = simdReciprocalOrZero(broadcast<3>(loadHalves(chassisMotion.inverseInertia)));
    chassisMotion.inverseInertia[3].setReal(1.0f / mass[0]);

    wheelsInfo.setSize(data->numWheels);
    for (int i = 0; i < wheelsInfo.getSize(); i++) {
        WheelInfo &wheel = wheelsInfo[i];
        wheel.contactPoint.position = D_14b2060[2];
        wheel.contactPoint.separatingNormal = D_14b2060[30];
        wheel.contactPoint.setDistance(1.0f);
        wheel.contactFriction = 0.0f;
        wheel.contactBodyId.value = 0x7fffffff;
        wheel.contactShapeKey = 0xffffffff;
        wheel.hardPointWs = _mm_setzero_ps();
        wheel.rayEndPointWs = _mm_setzero_ps();
        wheel.currentSuspensionLength = 0.0f;
        /* The chassis's spin axis is cleared with its neighbours, then set
         * (0x162bfa to 0x162c2b). */
        wheel.suspensionDirectionWs = _mm_setzero_ps();
        wheel.spinAxisChassisSpace = _mm_setzero_ps();
        wheel.spinAxisWs = _mm_setzero_ps();
        wheel.spinAxisChassisSpace = _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f);
        wheel.steeringOrientationChassisSpace.vec = D_14b2060[32];
        wheel.spinVelocity = 0.0f;
        wheel.noSlipIdealSpinVelocity = 0.0f;
        wheel.spinAngle = 0.0f;
        wheel.skidEnergyDensity = 0.0f;
        wheel.sideForce = 0.0f;
        wheel.forwardSlipVelocity = 0.0f;
        wheel.sideSlipVelocity = 0.0f;
    }

    isFixed.setSize(data->numWheels);
    for (int i = 0; i < isFixed.getSize(); i++) {
        isFixed[i] = false;
    }
    wheelsTimeSinceMaxPedalInput = 0.0f;

    mainSteeringAngle = 0.0f;
    mainSteeringAngleAssumingNoReduction = 0.0f;
    wheelsSteeringAngle.setSize(data->numWheels);
    for (int i = 0; i < wheelsSteeringAngle.getSize(); i++) {
        wheelsSteeringAngle[i] = 0.0f;
    }

    torque = 0.0f;
    rpm = 0.0f;
    isReversing = false;
    currentGear = 0;
    delayed = false;
    clutchDelayCountdown = 0.0f;

    wheelCollide->init(this);
    wheelCollide->alreadyUsed = true;
}

void hknpVehicleInstance::FUN_00162db0(const void *argument1, Slot16Output &out) const
{
    out.flag1 = false;
    out.flag0 = true;
    out.value8 = 0;
    out.vector70 = _mm_setzero_ps();
    out.vector20 = _mm_setzero_ps();
    out.vector10 = _mm_setzero_ps();
    out.unknown38 = 0;
    out.unknown30 = 0;
    out.rotation.col0 = D_14b2060[29];
    out.rotation.col1 = D_14b2060[30];
    out.rotation.col2 = D_14b2060[31];
}
