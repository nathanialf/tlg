/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_5948f08; /* derived name: a shape component's type (leaf_00e7c590.cpp) */

/* derived name: every shape component (of the type D_5948f08 points to, or
 * of one derived from it) in a node and the tree below it whose node's name
 * holds "skinShape", each put in `found` in turn by compare-and-swap, so the
 * last one found stays: the node's components searched under its reader
 * count (the first drop `lock dec dword ptr [r14+0x30]`, the later ones
 * through the address kept at rbp-0x30), then each child in turn (+0x40,
 * count +0x48) by the same call */
// NONMATCHING: 65/149 in a probe with func_00503fb0.cpp, 538 bytes as the base (single-unit
// isKindOf is a call): the base keeps set()'s null test of the component before its count is raised
// (`test r15, r15; je` at 0x53738f), which this build folds because the component is dereferenced
// (its node at +0x28) in the block before, where it is live in (LazyValueInfo's dereference rule);
// everything else is the base's (round 1119C, 2 compiles: Ref00503fb0 or AtomicRef0045c470 the same)
void FUN_005372b0(Object016b85e0 *node, AtomicRef0045c470<Object016b9108> *found) /* derived name */
{
    unsigned next = 0;
    for (Component00503fb0 *component = node->nextComponent(D_5948f08, next); component;
         component = node->nextComponent(D_5948f08, next)) {
        if (strstr(component->node->name.string(), "skinShape"))
            found->set(component);
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_005372b0(node->childAt(i), found);
}
