/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be878.h"

/* derived name: the constraint's motors switched to what its data holds: on
 * when the data has its motor (all three for a ragdoll), off without; with
 * `always` clear only when that differs from the data's own flag. Nothing
 * for a constraint with no data or no runtime. */
void Object016be878::switchMotors(bool always)
{
    if (!owner())
        return;
    const ConstraintData *source = owner()->data.get();
    if (!source)
        return;
    const hknpWorld &world = record28->world[unknown30];
    const hknpConstraint &constraint = world.constraintManager.constraints[constraintId.value];
    hkpConstraintData *data = constraint.data;
    if (!data || constraint.runtimeSize == 0)
        return;
    void *runtime = constraint.runtime;
    switch (source->kind) {
    case 4: {
        hkpLimitedHingeConstraintData *hinge = static_cast<hkpLimitedHingeConstraintData *>(data);
        const bool enabled = hinge->atoms.angMotor.motor != 0;
        if (always || hinge->atoms.angMotor.isEnabled != enabled)
            hinge->FUN_00079100(runtime, enabled);
        break;
    }
    case 5: {
        hkpPrismaticConstraintData *prismatic = static_cast<hkpPrismaticConstraintData *>(data);
        const bool enabled = prismatic->atoms.motor.motor != 0;
        if (always || prismatic->atoms.motor.isEnabled != enabled)
            prismatic->FUN_0007e910(runtime, enabled);
        break;
    }
    case 6: {
        hkpRagdollConstraintData *ragdoll = static_cast<hkpRagdollConstraintData *>(data);
        const bool enabled =
            ragdoll->FUN_0007e160() && ragdoll->FUN_0007dfc0() && ragdoll->FUN_0007e0a0();
        if (always || ragdoll->atoms.ragdollMotors.isEnabled != enabled)
            ragdoll->FUN_0007e220(runtime, enabled);
        break;
    }
    }
}
