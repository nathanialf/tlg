/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_object016b62b0.h"

/* derived names: a component handed to the world: a reference to it goes into the world's ring under
 * the ring's lock, unless the ring is full or the world takes none (+0x8350). Its callers are
 * FUN_00b4a0f0, FUN_00b4a510 and FUN_00e6b630 among others */
void FUN_01370460(World05938c40 *world, Object01343880 *component) /* derived name */
{
    if (world->unknown8350)
        return;
    const Ref00503fb0<Object016b9108> held(component);
    RefTable016bae90 &table = world->table328;
    table.lock.lock();
    const int waiting = table.writeIndex - table.readIndex;
    if (waiting < 0x1000)
        new (&table.references[table.writeIndex++ & 0xfff]) Ref00503fb0<Object016b9108>(held);
    table.lock.unlock();
}
