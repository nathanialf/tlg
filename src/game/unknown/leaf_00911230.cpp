/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_objects057c9390.h"

/* derived name: the navmesh added to the owner's list unless it is there
 * already, under the list's lock (a temporary counted reference held for the
 * add; the lock read again for the unlock, 0x9113d2) */
void FUN_00911230(Objects057c9390 *owner, Navmesh *navmesh) /* derived name */
{
    owner->lock118->lock();
    owner->add(AtomicRef0045c470<Navmesh>(navmesh));
    owner->lock118->unlock();
}
