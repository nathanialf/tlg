/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8150.h"

/* derived name: the complete destructor FUN_00c1bb30: the table and the
 * array emptied, then the members and the base torn down. FUN_00c1be30,
 * slot 1, is the deleting one. The destructor is the class's key function,
 * so this file emits the vtable. */
Object016b8150::~Object016b8150()
{
    table40.clear();
    array28.clear();
}
