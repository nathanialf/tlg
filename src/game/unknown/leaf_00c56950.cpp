/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"

/* derived name: the sum over a tree: slot 7 of the node plus this function
 * on each of its children (+0x40, their count at +0x48, both read once,
 * after the call). Called from FUN_002ca480 and many more. */
int FUN_00c56950(Object016b85e0 *node)
{
    int total = node->FUN_00c59010();
    const Ref00503fb0<Object016b9108> *child = node->children.begin();
    const Ref00503fb0<Object016b9108> *end = child + node->children.size();
    for (; child != end; ++child)
        total += FUN_00c56950(static_cast<Object016b85e0 *>(child->get()));
    return total;
}
