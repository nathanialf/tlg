/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object0092cba0.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_5820840; /* derived name: the child's type */

/* derived names: the object FUN_00231170 (17,498 bytes, not traced) works
 * on: its scene node at +0x100 and, at +0x5a0, the children it has
 * gathered, each held by a counted reference */
struct Owner00236a70 { /* derived name */
    u8 unknown0[0x100];
    Object016b85e0 *node; /* +0x100 */
    u8 unknown108[0x498];
    Array05943280<AtomicRef0045c470<Object0092cba0>> gathered; /* +0x5a0 */
};

/* derived names: every child of the owner's node of the type D_5820840
 * points to (FUN_00c57870 with a cursor) has its slot 14 called with 0 and
 * is kept, once, in the owner's array at +0x5a0; nothing for a node
 * without children. Called twice by FUN_00231170. */
void FUN_00236a70(Owner00236a70 *owner) /* derived name */
{
    if (owner->node->children.size() == 0)
        return;
    int cursor = 0;
    for (Object016b85e0 *child = FUN_00c57870(owner->node, D_5820840, &cursor); child;
         child = FUN_00c57870(owner->node, D_5820840, &cursor)) {
        Object0092cba0 *gathered = static_cast<Object0092cba0 *>(child);
        gathered->slot14(0);
        AtomicRef0045c470<Object0092cba0> reference(gathered);
        if (!owner->gathered.contains(reference))
            new (owner->gathered.append()) AtomicRef0045c470<Object0092cba0>(reference);
    }
}
