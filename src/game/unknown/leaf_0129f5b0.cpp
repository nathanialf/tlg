/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c3120.h"

/* derived name: the complete destructor: the object takes itself out of the
 * array it is entered in, clears the int at +0x1e0 and empties the reference at +0x1f8;
 * then the members are released, last first, and the base's destructor
 * FUN_00c1b7f0 runs as a tail call. FUN_0129fad0, slot 1, is the deleting one.
 * The destructor is the class's key function, so this file emits the
 * vtable. */
// As 0x11cf340: in the module Member0129f5b0's vtable merges with Object016d7bd8's, defined where its key function
// FUN_0148a850 is (leaf_0148a850.cpp), and 0x16d7bd8 is stored for both; single-unit they are two addresses.
Object016c3120::~Object016c3120()
{
    if (registry)
        registry->remove(this);
    if (active1e0 != 0)
        active1e0 = 0;
    held.clear();
}
