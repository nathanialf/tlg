/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_list00bed900.h"

/* derived name: the object put in its class's list under the holder's
 * mutex unless it is linked already (its link's next or its back pointer
 * set: 0xbed74e, 0xbed759), the list taking a reference of its own (raised
 * with no null test, as FUN_00bed900 does); FUN_00be7e10 and Object016c8000's
 * constructor (0xbe747d) pass it. The busy flag is cleared on both paths
 * and the unlock is a tail call (`jmp` at 0xbed8a8). */
// NONMATCHING: 19/109, 438 bytes for 419 (mini with leaf_00be7e10, round 2030C): the frame is 0x78
// for 0x68: the link's address (r14 + 0x38) is formed at the test (`lea rax; cmp [rax+8]`) and spilled
// across the lock's loop; the base tests [r14+0x38] and [r14+0x40] directly and forms it again after
// the lock (0xbed844). The test's `next` load is the link GEP itself (InstCombine's shouldMergeGEPs,
// InstructionCombining.cpp:958: an all-zero GEP over a GEP with other uses is not merged), so one value
// serves the test and the add. Lead: why the base rematerializes the lea instead of spilling it.
void FUN_00bed710(List00bed900 *list, const Ref00503fb0<Object016b9108> &object)
{
    scePthreadMutexLock(&list->mutex);
    list->busy = 1;
    Object016c8000 *item = static_cast<Object016c8000 *>(object.get());
    if (!item->next && !item->pprev) {
        addReference(item);
        list->objects48.add(item);
    }
    list->busy = 0;
    scePthreadMutexUnlock(&list->mutex);
}
