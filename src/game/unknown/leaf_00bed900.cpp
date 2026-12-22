/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_list00bed900.h"
#include "tlg_game_objectlist_add.h"

/* derived name: the object put in its class's list under the holder's
 * mutex, which takes a reference of its own (raised with no null test, as
 * FUN_00ce2900 does, leaf_00ce2900.cpp); Object016b7e18's constructor passes
 * itself. The unlock is a tail call (`jmp` at 0xbeda8f). */
// NONMATCHING: 97/104, 412 bytes against 410 (round 2030C; 73/105 in round 1832D): the barrier and the list's add (the link, the
// head stored as the link less 0x38) are the base's; left: register assignment and spill slots, the
// exchange's 1 and the lock's address in each other's register (r13 / r14), the three spills in other
// slots and the object's spill after the 1 (the base's at the join block's start), as FUN_013b0db0
void FUN_00bed900(List00bed900 *list, AtomicRef0045c470<Object016b9108> object)
{
    scePthreadMutexLock(&list->mutex);
    list->busy = 1;
    Object016b7e18 *item = static_cast<Object016b7e18 *>(object.get());
    addReference(item);
    list->objects80.add(item);
    list->busy = 0;
    scePthreadMutexUnlock(&list->mutex);
}

/* the list at +0x48: FUN_00bed710 adds an object to it */
template void ObjectList00ce2900<Object016c8000>::add(const AtomicRef0045c470<Object016c8000> &);
