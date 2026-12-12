/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"

/* derived name: the record of Object016ab4e8's type (leaf_0052e010.cpp) */
extern Type00503fb0 *D_57db358;

/* derived name: every component of the type D_57db358 points to, or of one
 * derived from it, in a node and the tree below it, each left in `found` in
 * turn, so the last one found stays: the node's components searched under
 * its reader count (the first drop `lock dec dword ptr [r14+0x30]`, the
 * later ones through the address kept in r15), then each child in turn
 * (+0x40, count +0x48) by the same call */
void FUN_00537b30(Object016b85e0 *node, Component00503fb0 **found) /* derived name */
{
    unsigned next = 0;
    for (Component00503fb0 *component = node->nextComponent(D_57db358, next); component;
         component = node->nextComponent(D_57db358, next))
        *found = component;
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_00537b30(node->childAt(i), found);
}
