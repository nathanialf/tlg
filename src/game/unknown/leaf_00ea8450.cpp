/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be8d0.h"

/* derived names: slots 3 and 5 of the vtable at 0x16be610 (its pointer at
 * 0x16be620), a factory of material objects over a description: slot 3
 * (FUN_00ea83b0) makes the description's object, slot 4 (FUN_00ea8440)
 * deletes one, slot 5 (FUN_00ea8450) updates one from its description. The
 * factory (this) is not read by any of them. Class and methods unknown. */
void FUN_00eb2500(Object016be8d0 *object, Desc00ea83b0 *desc); /* derived name */

/* FUN_00ea83b0: the description's object, made, set up from the description
 * and kept only when it holds a material (else detached and deleted, 0) */
Object00cef1f0 *FUN_00ea83b0(void *, Desc00ea83b0 *desc) /* derived name */
{
    Object00cef1f0 *object = desc->object38;
    if (!object) {
        Object016be8d0 *made = new Object016be8d0(desc);
        FUN_00eb2500(made, desc);
        if (!made->isValid()) {
            made->detach();
            delete made;
            return 0;
        }
        object = made;
    }
    return object;
}

int FUN_00ea8450(void *, Object016be8d0 *object) /* derived name */
{
    if (!object->desc18) {
        return 0;
    }
    FUN_00eb2500(object, object->desc18);
    return 1;
}
