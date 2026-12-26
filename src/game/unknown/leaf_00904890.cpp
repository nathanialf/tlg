/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the node of the tree under `node` (itself excluded) whose
 * Name at +0x210 is `name`: the children are searched first, under the
 * world's reader lock, then each child's tree in turn; null when none. Both
 * walks read the children's array and count once. */
Object016b85e0 *FUN_00904890(Object016b85e0 *node, const Name &name) /* derived name */
{
    D_5938c40->world->lockRead();
    Object016b9108 *found = 0;
    for (Ref00503fb0<Object016b9108> *child = node->children.begin(),
                                     *end = child + node->children.size();
         child != end; ++child) {
        Object016b9108 *object = child->get();
        if (object && static_cast<Object016b85e0 *>(object)->name210 == name) {
            found = object;
            break;
        }
    }
    D_5938c40->world->unlockRead();
    if (found)
        return static_cast<Object016b85e0 *>(found);
    for (Ref00503fb0<Object016b9108> *child = node->children.begin(),
                                     *end = child + node->children.size();
         child != end; ++child) {
        if (Object016b85e0 *object =
                FUN_00904890(static_cast<Object016b85e0 *>(child->get()), name))
            return object;
    }
    return 0;
}
