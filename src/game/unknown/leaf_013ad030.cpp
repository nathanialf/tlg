/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_013ad030: as FUN_0134cf50 (the found edges' null test). */
#include "tlg_game_kindcollect.h"
#include "tlg_game_object016b85e0.h"

/* derived names: FUN_013ad030 collects into the array every node of the tree
 * under `node` (itself first, then each child's tree in order: the children
 * at +0x40, their count at +0x48) whose type is D_59453d0's or derives from it,
 * a counted reference to each appended through FUN_00cb2ef0. Called from
 * FUN_00caf450 and itself. */
extern const Type00503fb0 *D_59453d0; /* derived name: the type of Counted00cb2ef0 */

void FUN_013ad030(Object016b85e0 *node,
                  Array05943280<Ref00503fb0<Counted00cb2ef0>> *found) /* derived name */
{
    if (Object016b9108 *object = kindOf(node, D_59453d0)) {
        Ref00503fb0<Counted00cb2ef0> reference(static_cast<Counted00cb2ef0 *>(object));
        FUN_00cb2ef0(found, reference);
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_013ad030(node->childAt(i), found);
}
