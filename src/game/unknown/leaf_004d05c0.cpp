/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aa4d0.h"

/* derived name: the complete destructor: FUN_00502f90 called with the
 * object, the reference at +0x260 emptied, then the members released, last first, then the base's
 * destructor FUN_00500bf0 runs as a tail call. FUN_004d0d40, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016aa4d0::~Object016aa4d0()
{
    FUN_00502f90();
    held260.clear();
}
