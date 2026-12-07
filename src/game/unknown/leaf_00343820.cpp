/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016a8710.h"

/* derived name: the complete destructor: nothing of its own; the members
 * are released, last first, then the base's. FUN_00343b50, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016a8710::~Object016a8710() {}

/* derived name: FUN_00343430, the constructor: the root's, the members made
 * empty (the pairs -1 and 1.0); in the body the pairs set again one by one,
 * the words cleared and 8.5 stored, the references at +0x88, +0x90, +0x78
 * and +0x80 emptied in that order, 0.2 stored and the names emptied with
 * no room kept (FUN_01344d90, tail-called) */
Object016a8710::Object016a8710(const Name &name) : Object016b9108(name)
{
    for (unsigned i = 0; i < 6; ++i) {
        pairs24[i].index = -1;
        pairs24[i].weight = 1.0f;
    }
    unknown54 = 0;
    unknown5c = 0;
    unknown60 = 0;
    unknown64 = 0;
    unknown68 = 8.5f;
    unknown6c = 0;
    unknown70 = 0;
    held88.clear();
    held90.clear();
    held78.clear();
    held80.clear();
    unknown58 = 0.2f;
    names98.clear(0);
}
