/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf260.h"

/* derived name: TricoParticleSwingSetNormal's type (its registration in
 * FUN_0092ddb0 stores it) */
extern const Type00503fb0 *D_58331f0;

/* derived names: slot 7 of the vtable at 0x16cf260 (its pointer at
 * 0x16cf2a8): the levels taken (FUN_00b3e370) from the object held at +0x18
 * when it is a swing set (of the type D_58331f0 points to, or one derived
 * from it), else from none; a tail call (FUN_0137e190's form). */
void Object016cf260::slot7()
{
    Object016b9108 *object = Object016cc450::unknown8.get();
    if (object && !object->isKindOf(D_58331f0))
        object = 0;
    FUN_00b3e370(static_cast<TricoParticleSwingSetNormal *>(object));
}
