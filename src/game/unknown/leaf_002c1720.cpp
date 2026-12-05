/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8110.h"

/* derived name: the complete destructor: FUN_002c1f50 called with the
 * object, then the members destroyed, the last first, then the base's
 * destructor FUN_00ab92c0 runs as a tail call. FUN_002c2560, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016a8110::~Object016a8110()
{
    FUN_002c1f50();
}
