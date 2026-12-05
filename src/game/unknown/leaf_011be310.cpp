/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c1a48.h"

/* derived name: the complete destructor: the object takes itself out of the
 * array it is entered in, clears the int at +0x2bc and empties the reference
 * at +0x2d8; then the members are released, last first, and the base's
 * destructor FUN_00c1b7f0 runs as a tail call. FUN_011befa0, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
// NONMATCHING: 2577 of 3201 bytes: the members at +0xc40 and +0xe50 (Member016d65a8): as an array the destructor is inlined in a loop the base holds unrolled; as two members it stays two calls; see scratch-archive/s692/model.md
Object016c1a48::~Object016c1a48()
{
    if (registry)
        registry->remove(this);
    if (active2bc != 0)
        active2bc = 0;
    held.clear();
}
