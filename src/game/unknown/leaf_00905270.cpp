/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00760920.h"
#include "tlg_game_object016b85e0.h"

extern const Type00503fb0 *D_5948f08; /* derived name: the type gathered */

/* derived name: a reference to the first component of the type at
 * 0x5948f08 of the node and of each node below it, appended to the array
 * (FUN_00906610), the node first, then its children in order */
void FUN_00905270(Array00906610 *found, Object016b85e0 *node) /* derived name */
{
    if (!node)
        return;
    if (Object01343880 *component = node->component(D_5948f08))
        found->push(Ref00503fb0<Counted00906610>(static_cast<Counted00906610 *>(component)));
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_00905270(found, node->childAt(i));
}
