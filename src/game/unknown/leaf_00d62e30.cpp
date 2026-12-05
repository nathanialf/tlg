/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_list00d62e30.h"
#include "tlg_game_object016ba7c0.h"

/* derived name: the object put in its class's list under the holder's
 * mutex, which takes a reference of its own (raised with no null test, as
 * FUN_00ce2900 does, leaf_00ce2900.cpp); Object016ba7c0's constructor passes
 * itself. Returns 1. */
// NONMATCHING: D88 (no `pushfq; pop rax; push rax; popfq` after the lock's exchanges), and the insertion: the base
// takes the object's link (`lea rax, [rdi+0x28]`) and stores the head as the link less 0x28 (`add rax, -0x28`)
int FUN_00d62e30(List00d62e30 *list, AtomicRef0045c470<Object016b9108> object)
{
    scePthreadMutexLock(&list->mutex);
    list->busy = 1;
    Object016ba7c0 *item = static_cast<Object016ba7c0 *>(object.get());
    addReference(item);
    list->objectsc0.add(item);
    list->busy = 0;
    scePthreadMutexUnlock(&list->mutex);
    return 1;
}
