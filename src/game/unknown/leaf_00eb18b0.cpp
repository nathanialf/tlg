/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lib_unknown.h"

/* derived names: the physics record at +0x28 (leaf_00eb1a20.cpp): its worlds at +0x38 */
struct Record00eb18b0 { /* derived name */
    u8 unknown0[0x38];
    hknpWorld *worlds; /* +0x38 */
};

/* derived names: what the owner's constraint is made from: its kind at
 * +0x38 (4 a limited hinge, 5 a prismatic, 6 a ragdoll: the constraint data
 * each case calls) */
struct Source00eb18b0 { /* derived name */
    u8 unknown0[0x38];
    int kind; /* +0x38 */
};

/* derived names: the owner at +0x20 (leaf_00eb1ff0.cpp's): its source at +0x60 */
struct Owner00eb18b0 { /* derived name */
    u8 unknown0[0x60];
    Source00eb18b0 *source; /* +0x60 */
};

/* derived names: the constraint object of leaf_00eb1a20.cpp (its constraint id at +0x34) */
struct Object00eb18b0 { /* derived name */
    u8 unknown0[0x20];
    Owner00eb18b0 *owner;   /* +0x20 */
    Record00eb18b0 *record; /* +0x28 */
    u32 worldIndex;         /* +0x30 */
    u32 constraintId;       /* +0x34 */
};

/* derived name: the constraint's motors switched to what its data holds: on
 * when the data has its motor (all three for a ragdoll), off without; with
 * `always` clear only when that differs from the data's own flag. Nothing
 * for a constraint with no data or no runtime. */
void FUN_00eb18b0(Object00eb18b0 *self, bool always)
{
    if (!self->owner)
        return;
    const Source00eb18b0 *source = self->owner->source;
    if (!source)
        return;
    const hknpWorld &world = self->record->worlds[self->worldIndex];
    const hknpConstraint &constraint = world.constraintManager.constraints[self->constraintId];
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
