/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_kindcollect.h"

/* the append of the arrays of meshes, 0xcb2ef0, never inlined (D106): its two
 * calls are FUN_013ad030's (0x13ad0af, 0x13ad126) */
template void RefArray0134f620<Object016d16a0>::push(const Ref00503fb0<Object016d16a0> &);

/* derived name: every mesh of the tree under `node` (itself first, then each
 * child's tree in order: the children at +0x40, their count at +0x48) put in
 * the array, a counted reference to each. Called from FUN_00caf450 and
 * itself. */
void FUN_013ad030(Object016b85e0 *node, RefArray0134f620<Object016d16a0> *found)
{
    if (node->isKindOfInLine(D_59453d0)) {
        Ref00503fb0<Object016d16a0> reference(static_cast<Object016d16a0 *>(node));
        found->push(reference);
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_013ad030(node->childAt(i), found);
}
