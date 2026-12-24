/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

int hknpWorld::FUN_0004ce80(const hknpMotionCinfo &cinfo)
{
    if (motionManager.firstFreeMotionId == 0x7fffffff) {
        signals.motionBufferFullSignal.fire(this, &motionManager);
    }
    const int motionId = motionManager.FUN_000475c0();
    motionManager.motions[motionId].FUN_001571c0(cinfo, spaceSplitter);
    if (object4f8->motionRecords.getSize() < motionId + 1) {
        object4f8->motionRecords.setSize(hkContainerHeapAllocator::get(), motionId + 1);
    }
    object4f8->motionRecords[motionId].FUN_00066860(motionId, cinfo.enableDeactivation);
    signals.motionCreatedSignal.fire(this, cinfo, motionId);
    return motionId;
}

void hknpMotion::FUN_001571c0(const hknpMotionCinfo &cinfo, const hknpSpaceSplitter *splitter)
{
    centerOfMass = cinfo.centerOfMassWorld;
    orientation = cinfo.orientation;
    storeHalves(inverseInertia,
                _mm_blend_ps(cinfo.inverseInertiaLocal, _mm_set1_ps(cinfo.inverseMass), 8));
    maxLinearAccelerationDistancePerStep.setRealRounded(cinfo.maxLinearAccelerationDistancePerStep);
    if (cinfo.motionPropertiesId.isValid()) {
        motionPropertiesId = cinfo.motionPropertiesId;
    } else {
        motionPropertiesId = hknpMotionPropertiesId(hknpMotionProperties::DYNAMIC);
    }
    Vec4 localAngularVelocity;
    FUN_000110c0(localAngularVelocity, orientation, cinfo.angularVelocity);
    linearVelocity = setXYZ_0(cinfo.linearVelocity);
    angularVelocity = setXYZ_0(localAngularVelocity);
    maxRotationPerStep.setRealRounded(cinfo.maxRotationPerStep);
    linearVelocityCage[0].setReal(0.0f);
    linearVelocityCage[1].setReal(0.0f);
    linearVelocityCage[2].setReal(0.0f);
    integrationFactor.setReal(0.0f);
    previousAngularVelocity.quad = _mm_setzero_ps();
    previousLinearVelocity.quad = _mm_setzero_ps();
    firstAttachedBodyId = 0x7fffffff;
    cellIndex = u8(cellOf(splitter, centerOfMass));
    solverId = 0x7fffffff;
    unknown3f = 1;
}
