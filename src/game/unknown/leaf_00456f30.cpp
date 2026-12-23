/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_windsendext.h"

/* derived names: an object with a skeleton at +0xc0 (as
 * leaf_0043c190.cpp's holder); its one caller is FUN_00ac2ea0 */
struct Holder00456f30 { /* derived name */
    u8 unknown0[0xc0];
    Skeleton0148a5e0 skeleton; /* +0xc0 */
};

extern const char D_15ca367[8];       /* derived name: the joint's name */
extern const Type00503fb0 *D_598a010; /* derived name: the component's type */

/* FUN_00456f30: the component of the type D_598a010 points to of the joint
 * the string at 0x15ca367 names in the holder's skeleton marked with flag
 * 0x800 at +0x40, under a reference of its own; nothing when the skeleton
 * has no model, there is no such joint or it has no such component */
void FUN_00456f30(Holder00456f30 *holder) /* derived name */
{
    Skeleton0148a5e0 skeleton = holder->skeleton;
    if (!skeleton.model)
        return;
    Joint0148a5e0 *joint = skeleton.joint(Name(D_15ca367, false));
    if (!joint)
        return;
    Object01343880 *found = joint->component(D_598a010);
    if (!found)
        return;
    Ref00503fb0<Object01343880> component(found);
    static_cast<WindSendExt *>(component.get())->Flags |= WindSendExt::Disabled;
}
