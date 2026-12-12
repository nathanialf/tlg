/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

extern const Type00503fb0 *D_5948eb8; /* derived name: the type of the children visited */

/* derived names: depth first from a node: every child of the type the
 * pointer at 0x5948eb8 holds is handed to the callback with its context
 * (the two callers at 0x53595b and 0x53599b pass FUN_005374d0 and
 * FUN_00537600 with a counted reference); then every child is walked the
 * same way. One index serves both loops, as in FUN_00d85d50. */
void FUN_01358440(Object016b85e0 *node, void (*visit)(Object016b85e0 *, void *),
                  void *context) /* derived name */
{
    int index = 0;
    while (Object016b85e0 *child = FUN_00c57870(node, D_5948eb8, &index))
        visit(child, context);
    for (index = 0; index < node->children.size(); ++index)
        FUN_01358440(node->childAt(index), visit, context);
}
