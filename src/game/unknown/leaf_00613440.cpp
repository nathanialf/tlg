/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c7d08.h"

/* derived names: the joint the name names in the model of the object, when
 * the object has one (bit 0 of its flags at +0x24), else null; the index
 * found through the model's table or its joints in turn (jointIndex,
 * inlined by the link). Called from 0x63ed53 (FUN_0063ec80) and 0x6552ce,
 * 0x6559db, 0x655ef0. */
Joint0148a5e0 *FUN_00613440(Object059453d8 *object, const Name *name) /* derived name */
{
    if (!object || !(object->flags24 & 1))
        return 0;
    Skeleton0148a5e0 skeleton = {FUN_00ca2f80(object)};
    if (!skeleton.model)
        return 0;
    const s16 index = skeleton.jointIndex(*name);
    if (index == -1)
        return 0;
    return skeleton.model->joints.at(index).get();
}

/* derived names: the same for the object in the slot given, when it is of
 * the type D_59453d8 points to (or derives from it), of the cameras' record
 * (Game057c9390's +0x40 at 0x41efa3, a camera's +0x28 at 0x691660); 17 call
 * sites, the first at 0x41c12d */
Joint0148a5e0 *FUN_00613520(Cameras057c9390 *self, u32 slot, const Name *name) /* derived name */
{
    Object016b9108 *object = self->objects1e8[slot];
    if (!object)
        return 0;
    return FUN_00613440(static_cast<Object059453d8 *>(kindOf(object, D_59453d8)), name);
}

void Cameras057c9390::removeCamera(int index)
{
    camera(index).clear();
}
