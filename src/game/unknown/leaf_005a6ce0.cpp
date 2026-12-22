/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab8e8.h"

/* LimitRotModifier's defaults (FUN_005a65d0): its kind 0x49, the six bones
 * of the two arms, a limit of 180 degrees for each */
Object016ab8e8::Object016ab8e8(const Name &name) : Object016b3c90(name), defaultTransitTime(0.2f)
{
    kind = 0x49;
    targetBoneNames.push(Name("jt_ArmUp_Lf", false));
    targetBoneNames.push(Name("jt_ArmLow_Lf", false));
    targetBoneNames.push(Name("jt_Hand_Lf", false));
    targetBoneNames.push(Name("jt_ArmUp_Rt", false));
    targetBoneNames.push(Name("jt_ArmLow_Rt", false));
    targetBoneNames.push(Name("jt_Hand_Rt", false));
    const unsigned count = targetBoneNames.size();
    for (unsigned i = 0; i < count; ++i)
        limitAngles.push(180.0f);
    conditionOp = 0;
}

/* derived name: the complete destructor: the body is empty; the members are
 * released, last first, then the base's destructor
 * is inlined (its vptr store, then the two names).
 * FUN_005a6e50, slot 1, is the deleting one. The destructor is the class's key
 * function, so this file emits the vtable. */
Object016ab8e8::~Object016ab8e8() {}
