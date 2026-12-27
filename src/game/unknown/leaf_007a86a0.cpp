/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_object016c7880.h"

static const float kTolerance = 0.0001f; /* derived name */

/* derived name: when they changed, the twist and the plane limits and the
 * cone's angle (or the parameter's, where its flag is set) given to the
 * ConstraintRagdoll, then the mark cleared */
void RagdollNodeConstraint::FUN_007a86a0()
{
    if (!limitsChanged)
        return;
    if (parameter.get()->FeatureFlags & 1)
        constraintRagdoll.get()->setTwistAngleLimits(parameter.get()->TwistAngleLimits);
    else
        constraintRagdoll.get()->setTwistAngleLimits(twistLimits);
    if (parameter.get()->FeatureFlags & 2)
        constraintRagdoll.get()->setPlaneAngleLimits(parameter.get()->PlaneAngleLimits);
    else
        constraintRagdoll.get()->setPlaneAngleLimits(planeLimits);
    if (parameter.get()->FeatureFlags & 4) {
        Object016d1b90 *ragdoll = constraintRagdoll.get();
        const float angle = parameter.get()->ConeHalfAngle;
        if (fabsf(ragdoll->coneHalfAngle - angle) > kTolerance) {
            ragdoll->coneHalfAngle = angle;
            ragdoll->flags |= 1;
        }
    } else {
        Object016d1b90 *ragdoll = constraintRagdoll.get();
        const float angle = coneHalfAngle;
        if (fabsf(ragdoll->coneHalfAngle - angle) > kTolerance) {
            ragdoll->coneHalfAngle = angle;
            ragdoll->flags |= 1;
        }
    }
    limitsChanged = 0;
}
