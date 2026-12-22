/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_renderable008f3650.h"

/* derived names: the first renderable (the class of the type the pointer at
 * 0x5948180 holds) in the tree under `node`: the node's own first (under its
 * reader count), else the first found in each child's tree in turn; null when
 * none. The node's own is a component converted to its class, so its null
 * is carried into the loop where a child's is the constant (0xe64c44,
 * 0xe64c6b) */
Renderable008f3650 *FUN_00e64be0(Object016b85e0 *node) /* derived name */
{
    Renderable008f3650 *found = static_cast<Renderable008f3650 *>(node->component(D_5948180));
    for (unsigned i = 0; !found && i < node->children.size(); ++i)
        found = FUN_00e64be0(node->childAt(i));
    return found;
}
