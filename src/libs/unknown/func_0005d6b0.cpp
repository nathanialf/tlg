/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The transform's orientation is the rotation's quaternion normalized
 * (Havok's hkQuaternion::set of a rotation, inline here: 0x1a1c0 is the
 * out-of-line first half). */
void FUN_0005d6b0(hknpWorld *self, int bodyId, const hkTransform *transform, int activation)
{
    hknpBody &body = self->bodyManager.bodies[bodyId];
    const Vec4 epsilon = D_14b2060[35];
    if (body.transform.FUN_00010e70(*transform, epsilon)) {
        return;
    }

    hkQuaternion orientation;
    orientation.setFromRotation(transform->rotation);
    orientation.normalize();
    body.setTransformKeepingW(*transform);
    self->FUN_0005c900(hknpBodyId(bodyId), &orientation, 0, activation);

    if (body.motionId == 0) {
        self->signals.staticBodyMovedSignal.fire(self, bodyId);
    }
    self->signals.bodyChangedSignal.fire(self, bodyId);
}
