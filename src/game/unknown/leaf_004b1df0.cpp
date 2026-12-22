/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aa1b0.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived name: FUN_004b1df0: each of the six nodes, when set, handed to
 * FUN_00c57220, and emptied by compare-and-swap; then the members, last first (the
 * table's entries back on its free list and its blocks freed, the
 * references, the array), and the base's destructor (FUN_004af8a0, a tail
 * call) */
SoldierTargetCondor::~SoldierTargetCondor()
{
    for (int i = 0; i < 6; ++i) {
        if (nodes610[i].get())
            FUN_00c57220(nodes610[i].get());
        nodes610[i].clear();
    }
}
