/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b3f50.h"

/* derived names: the complete destructor FUN_00ae9400: the array at +0x80
 * emptied (each reference released, then the block given back with no
 * capacity), then the members and the base torn down. The class's
 * key function: this unit emits the vtable and the deleting destructor
 * FUN_00ae95f0. */
Object016b3f50::~Object016b3f50()
{
    array80.clear();
}
