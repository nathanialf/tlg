/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"

/* derived name: the complete destructor: when the pointer at +0xc8 of the
 * object at 0x57c9390 is set, FUN_00507f80 with it and the object (as slot 9
 * does), then the names released, last first, then the scene node's
 * destructor as a tail call. FUN_00506fb0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
Object016aac80::~Object016aac80()
{
    if (D_57c9390->smallAnimals())
        FUN_00507f80(D_57c9390->smallAnimals(), this);
}
