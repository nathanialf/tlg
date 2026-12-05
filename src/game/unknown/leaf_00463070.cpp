/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a9ae0.h"

/* derived name: the complete destructor: FUN_004635a0 called with the
 * object and the pointer at +0x108 cleared, then the members released, last
 * first, then the root's destructor in line (its two names). FUN_00463580,
 * slot 1, is the deleting one. The destructor is the class's key function,
 * so this file emits the vtable. */
Object016a9ae0::~Object016a9ae0()
{
    FUN_004635a0();
    unknown108 = 0;
}
