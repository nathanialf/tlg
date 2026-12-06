/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node00822b10.h"

/* derived name: the pool given up (PoolRef01343090::shutdown()), both arrays
 * emptied and their blocks given back (Array05943280::clear()), then the node
 * handed to FUN_00c57220 as a tail call */
void FUN_00822b10(Node00822b10 *node) /* derived name */
{
    node->pool290.shutdown();
    node->references258.clear();
    node->references270.clear();
    FUN_00c57220(node);
}
