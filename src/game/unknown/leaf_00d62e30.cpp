/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b9d70.h"
#include "tlg_game_objectlist_add.h"
#include "tlg_game_object016ba7c0.h"

/* derived name: the object put in its class's list under the holder's
 * mutex, which takes a reference of its own (raised with no null test, as
 * FUN_00ce2900 does, leaf_00ce2900.cpp); Object016ba7c0's constructor passes
 * itself. Returns 1. */
// NONMATCHING: 97/105, 416 bytes against 418 (round 1832D): the barrier and the list's add (the link, the
// head stored as the link less the offset) are the base's; left: register assignment only, the exchange's 1
// and the lock's address in each other's callee-saved register (r13 / r14), as FUN_013b0db0
int Object016ba8e0::FUN_00d62e30(AtomicRef0045c470<Object016b9108> object)
{
    mutex8.lock();
    Object016ba7c0 *item = static_cast<Object016ba7c0 *>(object.get());
    addReference(item);
    listc0.add(item);
    mutex8.unlock();
    return 1;
}

/* the list at +0x88: Object016be370's constructor (FUN_00e97960) adds the
 * object to it */
template void ObjectList00ce2900<Object016be370>::add(const AtomicRef0045c470<Object016be370> &);
