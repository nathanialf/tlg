/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aeff0.h"

/* derived name: the complete destructor: FUN_00849a60 called with the
 * object, then the members released, last first, then the base's
 * destructor FUN_00d687e0 runs as a tail call. FUN_00849de0, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016aeff0::~Object016aeff0()
{
    FUN_00849a60();
}
