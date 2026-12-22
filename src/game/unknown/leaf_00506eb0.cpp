/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"

/* derived name: slot 9 of the vtable at 0x16aac80: the object's own slot 23
 * with 0, then the object taken out of the manager's points when there is a
 * manager (0x506ede: a tail call) */
void Object016aac80::slot9()
{
    slot23(0);
    if (D_57c9390->smallAnimals())
        D_57c9390->smallAnimals()->FUN_00507f80(this);
}
