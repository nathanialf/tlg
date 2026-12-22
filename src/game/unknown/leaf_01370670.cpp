/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_kindcollect.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_5948180; /* derived name: the type of the components visited */

/* derived names: depth first from a node: every component of the type the
 * pointer at 0x5948180 holds is handed to the callback with its context,
 * each found under the node's reader lock (nextComponent: the first drop
 * folds the count's address, `lock dec dword ptr [r15+0x30]`, the later
 * ones share r12; the first search written before the loop and the next
 * at its end, two copies in the base); then every child is walked the same way. The
 * components' twin of FUN_01358440. The children counted unsigned (`movsxd` at each
 * use). isKindOf is inlined by the link (func_00503fb0.cpp in the module). */
void FUN_01370670(Object016b85e0 *node, void (*visit)(Object01343880 *, void *),
                  void *context) /* derived name */
{
    unsigned next = 0;
    for (Object01343880 *component = node->nextComponent(D_5948180, next); component;
         component = node->nextComponent(D_5948180, next))
        visit(component, context);
    for (unsigned index = 0; index < node->children.size(); ++index)
        FUN_01370670(node->childAt(index), visit, context);
}
