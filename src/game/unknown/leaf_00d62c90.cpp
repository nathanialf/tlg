/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_list00d62e30.h"
#include "tlg_game_object016ba7f8.h"

/* derived name: the object put in its class's list under the holder's
 * mutex, which takes a reference of its own (raised with no null test, as
 * FUN_00d62e30 does for its sibling list, leaf_00d62e30.cpp);
 * Object016ba7f8's constructor passes itself. Returns 1. */
// NONMATCHING: D88 (no `pushfq; pop rax; push rax; popfq` after the lock's exchange at 0xd62cfa), as FUN_00d62e30
int FUN_00d62c90(List00d62e30 *list, AtomicRef0045c470<Object016b9108> object)
{
    scePthreadMutexLock(&list->mutex);
    list->busy = 1;
    Object016ba7f8 *item = static_cast<Object016ba7f8 *>(object.get());
    addReference(item);
    list->objects50.add(item);
    list->busy = 0;
    scePthreadMutexUnlock(&list->mutex);
    return 1;
}
