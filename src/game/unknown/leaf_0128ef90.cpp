/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016c2ef8.h"

/* derived name: the complete destructor: the object takes itself out of the
 * array it is entered in, clears the int at +0x204 and empties the reference at +0x220;
 * then the members are released, last first, and the base's destructor
 * FUN_00c1b7f0 runs as a tail call. FUN_0128f3b0, slot 1, is the deleting one.
 * The destructor is the class's key function, so this file emits the
 * vtable. */
Object016c2ef8::~Object016c2ef8()
{
    if (registry)
        registry->remove(this);
    if (active204 != 0) {
        if (object288)
            object288->release();
        object288 = 0;
        active204 = 0;
    }
    held.clear();
}
