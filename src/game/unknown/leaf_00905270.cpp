/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00760920.h"
#include "tlg_game_object016b85e0.h"

extern const Type00503fb0 *D_5948f08; /* derived name: the type gathered */

/* derived name: a reference to the first component of the type at
 * 0x5948f08 of the node and of each node below it, appended to the array
 * (FUN_00906610), the node first, then its children in order. The array's
 * class (tlg_game_counted00760920.h) is not yet traced as a component's,
 * so the component is converted through the root class. */
// NONMATCHING: 51/103 in a mini with func_00503fb0.cpp, leaf_013b7920.cpp and leaf_00906610.cpp (alone the
// link inlines the push: one caller); registers: the base keeps the node in r12, the count's address in r13
// and reloads the stack guard's address after the release (r15), the build keeps the guard's in r12 throughout.
void FUN_00905270(Array00906610 *found, Object016b85e0 *node) /* derived name */
{
    if (!node)
        return;
    if (Component00503fb0 *component = node->component(D_5948f08))
        found->push(Ref00503fb0<Counted00906610>(
            static_cast<Counted00906610 *>(static_cast<Object016b9108 *>(component))));
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_00905270(found, node->childAt(i));
}
