/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b7e18.h"
#include "tlg_game_objectlist.h"
#include "tlg_sce_kernel.h"

/* derived names: the object at +0xb8 of the one at 0x5938c40, as far as
 * FUN_00bed900 reads it: a mutex at +0x8 and a busy flag at +0x10 held
 * around the change (as the list of leaf_00d62e30.cpp), and the list of the
 * Object016b7e18 at +0x80 */
struct List00bed900 { /* derived name */
    u8 unknown0[0x8];
    pthread_mutex_t mutex; /* +0x8 */
    int busy;              /* +0x10 */
    u8 unknown14[0x6c];
    ObjectList00ce2900<Object016b7e18> objects80; /* +0x80 */
};

/* derived name: the object put in its class's list under the holder's
 * mutex, which takes a reference of its own (raised with no null test, as
 * FUN_00ce2900 does, leaf_00ce2900.cpp); Object016b7e18's constructor passes
 * itself. The unlock is a tail call (`jmp` at 0xbeda8f). */
// NONMATCHING: 73/105, 413 bytes against 410 (round 1832D): the barrier and the list's add (the link, the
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
