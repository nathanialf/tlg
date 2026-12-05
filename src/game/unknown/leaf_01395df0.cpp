/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_multibase.h"

/* derived names: slot 7 of the vtable at 0x16cf260 (its pointer at
 * 0x16cf2a8): FUN_00b3e370 with the object at +0x18 when it is of the type
 * D_58331f0 points to (or one derived from it), else with null; a tail call
 * (FUN_0137e190's form). FUN_00b3e370's parameters and return are not
 * traced. */
extern const Type00503fb0 *D_58331f0; /* derived name: the target's type */

void FUN_00b3e370(Object01395de0 *self, Object016b9108 *object); /* derived name */

void Object01395de0::FUN_01395df0()
{
    Object016b9108 *object = member8;
    if (object && !object->isKindOf(D_58331f0))
        object = 0;
    FUN_00b3e370(this, object);
}
