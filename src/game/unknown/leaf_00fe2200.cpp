/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object00fe9c50.h"
#include "tlg_game_object016c03f8.h"

/* derived name: the complete destructor: the object takes itself out of the
 * array it is entered in, clears the int at +0x234 and empties the reference at +0x250;
 * then the members are released, last first, and the base's destructor
 * FUN_00c1b7f0 runs as a tail call. FUN_00fe26f0, slot 1, is the deleting one.
 * The destructor is the class's key function, so this file emits the
 * vtable. */
Object016c03f8::~Object016c03f8()
{
    if (registry)
        registry->remove(this);
    if (active234 != 0) {
        FUN_00fe9c50(object2c8);
        delete object2c8;
        object2c8 = 0;
        if (object2b8)
            object2b8->release();
        object2b8 = 0;
        if (object2c0)
            object2c0->release();
        object2c0 = 0;
        active234 = 0;
    }
    held.clear();
}
