/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_list00bed900.h"

/* derived name: the object put in its class's list under the holder's
 * mutex unless it is linked already (its link's next or its back pointer
 * set: 0xbed74e, 0xbed759), the list taking a reference of its own (raised
 * with no null test inside the list's add, whose body this unit does not
 * see: the link's address formed again at 0xbed844); FUN_00be7e10 and Object016c8000's
 * constructor (0xbe747d) pass it. The busy flag is cleared on both paths
 * and the unlock is a tail call (`jmp` at 0xbed8a8). */
void FUN_00bed710(List00bed900 *list, const AtomicRef0045c470<Object016c8000> &object)
{
    scePthreadMutexLock(&list->mutex);
    list->busy = 1;
    if (!object->next && !object->pprev)
        list->objects48.add(object);
    list->busy = 0;
    scePthreadMutexUnlock(&list->mutex);
}
