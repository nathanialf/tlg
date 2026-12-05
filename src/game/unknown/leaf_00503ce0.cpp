/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aab80.h"

/* derived name: the complete destructor: FUN_00505df0 called with the
 * object, then the members released, last first, then the bases' (the
 * root's two names). FUN_00503f90, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the
 * vtable. */
Object016aab80::~Object016aab80()
{
    FUN_00505df0();
}
