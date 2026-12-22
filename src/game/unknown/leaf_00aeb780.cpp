/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b41d8.h"

/* derived names: the complete destructor FUN_00aeb780: the array at +0x78
 * emptied (each reference released, then the block given back with no
 * capacity), then the members and the other arrays and the base torn down. The class's
 * key function: this unit emits the vtable and the deleting destructor
 * FUN_00aeba30. */
Object016b41d8::~Object016b41d8()
{
    array78.clear();
}
