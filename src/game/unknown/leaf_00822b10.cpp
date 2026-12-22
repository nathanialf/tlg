/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7948.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived name: the pool given up (PoolRef01343090::shutdown()), both arrays
 * emptied and their blocks given back (Array05943280::clear()), then the graph
 * handed to FUN_00c57220 as a tail call */
void Object016c7948::FUN_00822b10()
{
    pool290.shutdown();
    PathNode.clear();
    PathEdge.clear();
    FUN_00c57220(this);
}
