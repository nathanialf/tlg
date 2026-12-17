/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_kindcollect.h"
#include "tlg_game_object016b85e0.h"

/* derived names: FUN_0139b3d0 collects into the array every node of the tree
 * under `node` (itself first, then each child's tree in order: the children
 * at +0x40, their count at +0x48) whose type is D_59473c0's or derives from it,
 * a counted reference to each appended through FUN_00b44410. Called from
 * FUN_0094db10 and itself. */
extern Type00503fb0 *D_59473c0; /* derived name: the type of Counted00b44410 */

/* derived name: FUN_00b44410 appends a reference to the array (tlg_game_array.h's
 * push; the growth is the header's); the body is FUN_001b59d0's byte for byte.
 * Never inlined (D106): the base's two call sites are calls in FUN_0139b3d0
 * (0x139b44f, 0x139b4c6), its only references (xref.py) */
NOINLINE void FUN_00b44410(Array05943280<Ref00503fb0<Counted00b44410>> *array,
                           const Ref00503fb0<Counted00b44410> &value)
{
    array->push(value);
}

void FUN_0139b3d0(Object016b85e0 *node,
                  Array05943280<Ref00503fb0<Counted00b44410>> *found) /* derived name */
{
    if (node->isKindOfInLine(D_59473c0)) {
        Ref00503fb0<Counted00b44410> reference(static_cast<Counted00b44410 *>(node));
        FUN_00b44410(found, reference);
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_0139b3d0(node->childAt(i), found);
}
