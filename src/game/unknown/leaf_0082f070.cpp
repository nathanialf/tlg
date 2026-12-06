/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node0082f070.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_types.h"

/* derived names: the node and every node under it asked for state 3,
 * children first (the count read once); a node already in state 3 sets bit
 * 7 of its owner's flags */
void FUN_0082f070(Node0082f070 *node)
{
    const unsigned count = node->children.size();
    for (unsigned i = 0; i < count; ++i)
        FUN_0082f070(node->children.at(i));
    node->request = 3;
    if (node->state == 3)
        node->owner->flags |= 0x80;
}

void FUN_0082de80(Node0082f070 *node); /* derived name: not traced */

/* derived names: every node under the node first (the children walked from
 * the first to the end taken once), then the node itself to FUN_0082de80;
 * an owner whose flag bit 0 is clear is then handed to FUN_00c55dd0 with
 * the pointer at +0x108 of the object at 0x5938c40: the owner and the
 * world are nodes there (tlg_game_object016b85e0.h), the world the parent
 * the owner is given; their classes here are not yet written over the
 * node's */
void FUN_0082de00(Node0082f070 *node)
{
    for (Node0082f070 *const *child = node->children.begin(), *const *end = node->children.end();
         child != end; ++child)
        FUN_0082de00(*child);
    FUN_0082de80(node);
    if (!(node->owner->flags & 1))
        FUN_00c55dd0(reinterpret_cast<Object016b85e0 *>(node->owner),
                     reinterpret_cast<Object016b85e0 *>(D_5938c40->world), 0);
}
