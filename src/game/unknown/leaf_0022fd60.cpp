/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7978.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived name: the complete destructor: each entry that holds a node
 * hands it to FUN_00c57220 and empties its reference by compare-and-swap
 * (FUN_00231020's loop, the index signed: `movsxd rax, r13d`), the pool
 * closed and its reference emptied, then the members released, last first (the entries through
 * their destructor 0x1347ab0, the two arrays through 0x134f620), and the
 * root's destructor inlined. FUN_002307b0 is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
Object016a7978::~Object016a7978()
{
    for (unsigned i = 0; i < entries.size(); ++i) {
        if (entries.at(i).node.get()) {
            FUN_00c57220(entries.at(i).node.get());
            entries.at(i).node.clear();
        }
    }
    pool660.closeAndClear();
}
