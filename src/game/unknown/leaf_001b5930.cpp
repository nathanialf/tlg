/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name */

/* derived name: the node taken out of its parent (FUN_00c57220) and one
 * reference to it dropped, unless bit 0 of its word at +0x24 is set and
 * more than two references hold it; answers whether it was taken out. No
 * direct call reaches it in the executable */
int FUN_001b5930(Object016b85e0 *node)
{
    if ((node->unknown24 & 1) && node->references > 2)
        return 0;
    FUN_00c57220(node);
    dropReference(node);
    return 1;
}
