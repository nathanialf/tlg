/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016ba730.h"

extern Type00503fb0 *D_5948f08; /* derived name: a shape component's type (leaf_00e7c590.cpp) */

/* derived name: every shape component (of the type D_5948f08 points to, or
 * of one derived from it) in a node and the tree below it whose node's name
 * holds "skinShape", each put in `found` in turn by compare-and-swap, so the
 * last one found stays: the node's components searched under its reader
 * count (the first drop `lock dec dword ptr [r14+0x30]`, the later ones
 * through the address kept at rbp-0x30), then each child in turn (+0x40,
 * count +0x48) by the same call */
void FUN_005372b0(Object016b85e0 *node, AtomicRef0045c470<Object016ba730> *found) /* derived name */
{
    unsigned next = 0;
    for (Object016ba730 *skin = static_cast<Object016ba730 *>(node->nextComponent(D_5948f08, next));
         skin; skin = static_cast<Object016ba730 *>(node->nextComponent(D_5948f08, next))) {
        if (strstr(skin->node->name.string(), "skinShape"))
            found->set(skin);
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_005372b0(node->childAt(i), found);
}
