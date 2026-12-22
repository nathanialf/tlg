/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"

/* the scan of tlg_game_object016b85e0.h. It has no address of its own: the
 * link inlines it at every call; out of line, `next` escapes in its caller,
 * whose later calls are then no tail calls (0xb4a510: slot 47 called, then
 * `ret`) */
Object01343880 *Object016b85e0::nextComponent(const Type00503fb0 *type, unsigned &next)
{
    lockRead();
    Object01343880 *found = 0;
    for (unsigned i = next; i < components.size(); ++i) {
        if (::isKindOf(componentAt(i)->type, type)) {
            found = componentAt(i);
            next = i + 1;
            break;
        }
    }
    unlockRead();
    return found;
}
