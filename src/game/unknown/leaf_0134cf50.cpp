/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_kindcollect.h"
#include "tlg_game_object016b85e0.h"

/* derived names: FUN_0134cf50 collects into the array every node of the tree
 * under `node` (itself first, then each child's tree in order: the children
 * at +0x40, their count at +0x48) whose type is D_57ce8f8's or derives from it,
 * a counted reference to each appended through FUN_00351820. Called from
 * FUN_003496c0 and itself. */
extern Type00503fb0 *
    D_57ce8f8; /* derived name: Object016a87b8's type (FUN_00344510 leaves it for the constructor) */

/* derived name: FUN_00351820 appends a reference to the array (tlg_game_array.h's
 * push; the growth is the header's); the body is FUN_001b59d0's byte for byte.
 * Never inlined (D106): the base's two call sites are calls in FUN_0134cf50
 * (0x134cfcf, 0x134d046), its only references (xref.py; qref.py empty) */
NOINLINE void FUN_00351820(Array05943280<Ref00503fb0<Object016a87b8>> *array,
                           const Ref00503fb0<Object016a87b8> &value)
{
    array->push(value);
}

void FUN_0134cf50(Object016b85e0 *node,
                  Array05943280<Ref00503fb0<Object016a87b8>> *found) /* derived name */
{
    if (node->isKindOfInLine(D_57ce8f8)) {
        Ref00503fb0<Object016a87b8> reference(static_cast<Object016a87b8 *>(node));
        FUN_00351820(found, reference);
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_0134cf50(node->childAt(i), found);
}
