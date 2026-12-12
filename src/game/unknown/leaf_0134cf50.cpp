/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_0134cf50: the walk's two found edges: the base tests the object for null only on the parent walk's edge (the reference made without the count raised when null) and not on the first compare's; this source tests once after the merge. */
#include "tlg_game_kindcollect.h"
#include "tlg_game_object016b85e0.h"

/* derived names: FUN_0134cf50 collects into the array every node of the tree
 * under `node` (itself first, then each child's tree in order: the children
 * at +0x40, their count at +0x48) whose type is D_57ce8f8's or derives from it,
 * a counted reference to each appended through FUN_00351820. Called from
 * FUN_003496c0 and itself. */
extern Type00503fb0 *
    D_57ce8f8; /* derived name: Object016a87b8's type (FUN_00344510 leaves it for the constructor) */

void FUN_0134cf50(Object016b85e0 *node,
                  Array05943280<Ref00503fb0<Object016a87b8>> *found) /* derived name */
{
    if (Object016b9108 *object = kindOf(node, D_57ce8f8)) {
        Ref00503fb0<Object016a87b8> reference(static_cast<Object016a87b8 *>(object));
        FUN_00351820(found, reference);
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_0134cf50(node->childAt(i), found);
}
