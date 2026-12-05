/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b6b30.h"

/* derived name: the complete destructor: the spells stopped first
 * (FUN_00b611a0, as Object016b2298's destructor does), then the members
 * released, last first. FUN_00b619b0 is the deleting one. The destructor is
 * the class's key function, so this file emits the vtable. */
Object016b6b30::~Object016b6b30()
{
    FUN_00b611a0();
}
