/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_object016d25b0.h"

extern const char D_15ca367[8];       /* derived name: the joint's name */
extern const Type00503fb0 *D_598a010; /* derived name: the component's type */

/* FUN_00456f30: the component of the type D_598a010 points to of the joint
 * the string at 0x15ca367 names in the soldier's skeleton marked with flag
 * 0x800 at +0x40, under a reference of its own; nothing when the skeleton
 * has no model, there is no such joint or it has no such component */
void FUN_00456f30(SimpleSoldierAi2Ext *soldier) /* derived name */
{
    Skeleton0148a5e0 skeleton = soldier->skeleton;
    if (!skeleton.model)
        return;
    Joint0148a5e0 *joint = skeleton.joint(Name(D_15ca367, false));
    if (!joint)
        return;
    Object01343880 *found = joint->component(D_598a010);
    if (!found)
        return;
    Ref00503fb0<Object01343880> component(found);
    static_cast<Object016d25b0 *>(component.get())->Flags |= Object016d25b0::Disabled;
}
