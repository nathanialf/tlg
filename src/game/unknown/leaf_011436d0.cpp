/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016c16c0.h"

/* derived name: the complete destructor: the object takes itself out of the
 * array it is entered in, clears the int at +0x200 and empties the reference at +0x218;
 * then the members are released, last first, and the base's destructor
 * FUN_00c1b7f0 runs as a tail call. FUN_01143a10, slot 1, is the deleting one.
 * The destructor is the class's key function, so this file emits the
 * vtable. */
Object016c16c0::~Object016c16c0()
{
    if (registry)
        registry->remove(this);
    if (active200 != 0)
        active200 = 0;
    held.clear();
}
