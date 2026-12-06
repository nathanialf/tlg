/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node001b5840.h"

/* the node whose name is the key's, the node itself first, then each
 * child's subtree in turn (the count read once); null when there is none */
Node001b5840 *FUN_001b5840(const Key001b5840 *key, Node001b5840 *node) /* derived name */
{
    if (!node)
        return 0;
    if (node->id == (int)key->name.index)
        return node;
    const unsigned count = node->children.size();
    for (unsigned i = 0; i < count; ++i) {
        Node001b5840 *found = FUN_001b5840(key, node->children.at(i));
        if (found)
            return found;
    }
    return 0;
}
