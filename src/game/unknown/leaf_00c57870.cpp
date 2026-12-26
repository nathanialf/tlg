/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_type.h"

/* derived names: the node's next child whose type is `type` or derives from
 * it (tlg_game_object016b85e0.h), under the world's reader lock: from the
 * cursor's index on, the cursor left after the child found */
// The child is read again once it is found (0xc57903): isA() compares its own type here and only the walk
// over the parents is a call until the link.
Object016b85e0 *FUN_00c57870(Object016b85e0 *node, const Type00503fb0 *type, int *cursor)
{
    D_5938c40->world->lockRead();
    Object016b85e0 *found = 0;
    for (unsigned i = cursor ? *cursor : 0; i < node->children.size(); ++i) {
        if (isA(node->childAt(i), type)) {
            if (cursor)
                *cursor = i + 1;
            found = node->childAt(i);
            break;
        }
    }
    D_5938c40->world->unlockRead();
    return found;
}
