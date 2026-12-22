/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_object016c7880.h"

static const float kTolerance = 0.0001f; /* derived name */

/* the distance between two floats, as leaf_00a67e40.cpp's */
static inline float difference(float a, float b) /* derived name */
{
    return a - b > 0.0f ? a - b : b - a;
}

/* the pair set to the source's when either float is off by more than the
 * tolerance, the change marked */
static inline void follow(Object016d1b90 *ragdoll, float (&pair)[2],
                          const float (&source)[2]) /* derived name */
{
    if (difference(pair[0], source[0]) > kTolerance ||
        difference(pair[1], source[1]) > kTolerance) {
        pair[0] = source[0];
        pair[1] = source[1];
        ragdoll->flags |= 1;
    }
}

/* derived name: when they changed, the twist and the plane limits and the
 * cone's angle (or the parameter's, where its flag is set) given to the
 * ConstraintRagdoll, then the mark cleared */
// NONMATCHING: 12/128, 659 bytes for 563 (1 compile): the two arms of each
// pair (the override's or the object's) are merged here after the first
// compare, the source's address a phi (lea in each arm, one compare and copy);
// the base keeps each arm's compares and copy apart and shares only the
// second float's store and the mark. The source of that split is the lead.
void RagdollNodeConstraint::FUN_007a86a0()
{
    if (!limitsChanged)
        return;
    if (parameter.get()->FeatureFlags & 1)
        follow(constraintRagdoll.get(), constraintRagdoll.get()->twistAngleLimits,
               parameter.get()->TwistAngleLimits);
    else
        follow(constraintRagdoll.get(), constraintRagdoll.get()->twistAngleLimits, twistLimits);
    if (parameter.get()->FeatureFlags & 2)
        follow(constraintRagdoll.get(), constraintRagdoll.get()->planeAngleLimits,
               parameter.get()->PlaneAngleLimits);
    else
        follow(constraintRagdoll.get(), constraintRagdoll.get()->planeAngleLimits, planeLimits);
    const float angle =
        parameter.get()->FeatureFlags & 4 ? parameter.get()->ConeHalfAngle : coneHalfAngle;
    Object016d1b90 *ragdoll = constraintRagdoll.get();
    if (fabsf(ragdoll->coneHalfAngle - angle) > kTolerance) {
        ragdoll->coneHalfAngle = angle;
        ragdoll->flags |= 1;
    }
    limitsChanged = 0;
}
