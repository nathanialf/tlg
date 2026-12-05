/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae1c0.h"

/* derived name: the complete destructor: FUN_007f9b40 called with the
 * object, then the members released, last first, then the scene node's
 * destructor FUN_00c55550 runs as a tail call. FUN_007fa060, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016ae1c0::~Object016ae1c0()
{
    FUN_007f9b40();
}
