/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ae9a0.h"
#include "tlg_game_object016b85e0.h"

/* derived name: Object016ae9a0's type (its creator leaves it for the root's
 * constructor, leaf_0081af10.cpp) */
extern Type00503fb0 *D_581b788;

/* derived name: every Object016ae9a0 under a node, the node's own first
 * child of that type (FUN_00c57870 from the start) appended as a reference,
 * then each child's in turn (FUN_00903c90 calls it with its list) */
void FUN_00905d40(Array05943280<Ref00503fb0<Object016ae9a0>> *list, Object016b85e0 *node)
{
    if (!node)
        return;
    if (Object016ae9a0 *found = static_cast<Object016ae9a0 *>(FUN_00c57870(node, D_581b788, 0)))
        list->pushOwned(Ref00503fb0<Object016ae9a0>(found));
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_00905d40(list, node->childAt(i));
}
