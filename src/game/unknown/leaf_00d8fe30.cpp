/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_task00d908d0.h"

/* derived names: a job (its address stored at 0xd8db2f) that runs
 * FUN_00c56950 on its node under a read lock of the world, as FUN_00ca2880
 * does, and adds the result atomically to the count its task points to. */
void FUN_00d8fe30(Object00d908d0 *task) /* derived name */
{
    int *total = task->total;
    Object016b85e0 *node = task->node;
    D_5938c40->world->lockRead();
    int value = FUN_00c56950(node);
    D_5938c40->world->unlockRead();
    __sync_fetch_and_add(total, value);
}
