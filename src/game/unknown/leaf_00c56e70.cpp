/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object013b3a80.h"

/* derived names: an entry for the two objects and the int appended to the
 * world's array at +0x8338 under the array's lock, the second argument
 * first in the pair; the entry made after the lock is taken and let go
 * before it is given back (FUN_01367090 at 0xc570dc, then the unlock);
 * called by FUN_009f9c50, FUN_009fa9f0 and FUN_013330a0 */
void FUN_00c56e70(Object016b9108 *second, Object016b9108 *first, int kind)
{
    World05938c40 *world = D_5938c40->world.get();
    world->events.lock.lock();
    world->events.pushOwned(Event00c56e70{
        {AtomicRef0045c470<Object016b9108>(first), AtomicRef0045c470<Object016b9108>(second)},
        kind});
    world->events.lock.unlock();
}
