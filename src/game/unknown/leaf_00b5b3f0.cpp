/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b6ac8.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the complete destructor: the pool given up, the component
 * at +0xc0, when there is one, taken out of its node under the world's
 * write lock if bit 0 of the node's +0x24 is set (the world read before the
 * lock and again for the unlock, as removeLocked of leaf_00b554d0.cpp does)
 * and the reference emptied by compare-and-swap; then the members
 * released, last first, and the root's destructor inlined. FUN_00b5bc20 is
 * the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
Object016b6ac8::~Object016b6ac8()
{
    pool48.shutdown();
    if (Object01343880 *child = childc0.get()) {
        Object016b85e0 *node = static_cast<Object016b85e0 *>(child->unknown28);
        if (node && (node->unknown24 & 1)) {
            D_5938c40->world->lockWrite();
            node->removeChild(child);
            D_5938c40->world->unlockWrite();
        }
        childc0.clear();
    }
}
