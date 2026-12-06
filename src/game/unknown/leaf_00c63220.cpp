/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"

/* a new object to hold links and receive messages, its ring of `capacity`
 * slots (rounded up to a power of two); null for a capacity of 0, and the
 * object deleted again (its slot 1) when the ring gets no block */
Object016bdb18 *FUN_00c63220(unsigned capacity) /* derived name */
{
    if (!capacity)
        return 0;
    Object016bdb18 *object = new Object016bdb18;
    if (!object->queued10.allocate(capacity)) {
        delete object;
        return 0;
    }
    return object;
}
