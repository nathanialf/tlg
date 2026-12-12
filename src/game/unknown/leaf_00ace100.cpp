/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00ace100.h"

/* derived names: the node, when it is of that class, or else every node
 * under it in turn, switched on or off; the count of children read once */
void FUN_00ace100(Object016b85e0 *node, bool on) /* derived name */
{
    if (!node)
        return;
    if (node->isKindOf(D_593a6c0)) {
        static_cast<Object00ace100 *>(node)->setOn(on);
        return;
    }
    int count = node->children.size();
    for (int i = 0; i < count; ++i)
        FUN_00ace100(node->children.at(i).get(), on);
}
