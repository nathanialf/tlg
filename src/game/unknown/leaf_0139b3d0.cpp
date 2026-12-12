/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_0139b3d0: as FUN_0134cf50 (the found edges' null test). */
#include "tlg_game_kindcollect.h"
#include "tlg_game_object016b85e0.h"

/* derived names: FUN_0139b3d0 collects into the array every node of the tree
 * under `node` (itself first, then each child's tree in order: the children
 * at +0x40, their count at +0x48) whose type is D_59473c0's or derives from it,
 * a counted reference to each appended through FUN_00b44410. Called from
 * FUN_0094db10 and itself. */
extern Type00503fb0 *D_59473c0; /* derived name: the type of Counted00b44410 */

void FUN_0139b3d0(Object016b85e0 *node,
                  Array05943280<Ref00503fb0<Counted00b44410>> *found) /* derived name */
{
    if (Object016b9108 *object = kindOf(node, D_59473c0)) {
        Ref00503fb0<Counted00b44410> reference(static_cast<Counted00b44410 *>(object));
        FUN_00b44410(found, reference);
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_0139b3d0(node->childAt(i), found);
}
