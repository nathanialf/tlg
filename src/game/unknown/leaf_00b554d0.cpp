/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b6a28.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_5939080; /* derived name: the scene node's type */

/* the child taken out of the node under the world's write lock: the child
 * is read before the lock is taken (`mov r15, [r14+0x68]` before `call
 * 0xd8f040`) */
static inline void removeLocked(Object016b85e0 *node, Object016b9108 *child) /* derived name */
{
    D_5938c40->world->lockWrite();
    node->removeChild(child);
    D_5938c40->world->unlockWrite();
}

Object016b6a28::~Object016b6a28()
{
    if (unknown38 != 0) {
        if (node50.index != 0) {
            Object016b85e0 *node = findNamed<Object016b85e0>(node50, D_5939080);
            if (node)
                removeLocked(node, child68.get());
        }
        child68.clear();
        unknown38 = 0;
    }
}
