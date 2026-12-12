/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_598a630; /* derived name: the component type collected */

/* FUN_005c1550: the node's first component of the type D_598a630 points to
 * (under the node's reader lock) appended to the array, then the same for
 * every child, depth first */
void FUN_005c1550(Array05943280<Ref00503fb0<Object016b9108>> *array, Object016b85e0 *node)
{
    if (!node)
        return;
    if (Component00503fb0 *found = node->component(D_598a630)) {
        Ref00503fb0<Object016b9108> reference(found);
        array->pushOwned(reference);
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_005c1550(array, node->childAt(i));
}
