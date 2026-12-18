/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"

/* derived names: slot 9 of the vtable at 0x16aac80 (Object016aac80): calls
 * the object's own slot 23 with 0, then, when the pointer at +0xc8 of the
 * object at 0x57c9390 is set, FUN_00507f80 with it and the object, as a tail
 * call. Method unknown. */
void FUN_00506eb0(Object016aac80 *self) /* derived name */
{
    self->slot23(0);
    if (D_57c9390->smallAnimals())
        FUN_00507f80(D_57c9390->smallAnimals(), self);
}
