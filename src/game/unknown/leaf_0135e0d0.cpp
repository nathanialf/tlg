/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_lists0135e0d0.h"

/* FUN_0135e0d0: every list's items deleted, then the list emptied and its
 * block given back */
void Lists0135e0d0::clear()
{
    for (int i = 0; i < 5; ++i) {
        Array01343a80<Item0135e0d0 *> &list = lists[i];
        for (unsigned j = 0; j < list.size(); ++j)
            delete list.at(j);
        list.clear(0);
    }
}
