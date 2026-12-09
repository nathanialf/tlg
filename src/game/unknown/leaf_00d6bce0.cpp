/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c8208.h"

/* slot 15: the first task of the pending list whose waits are all done
 * moved to the finished list (one a call: the walk stops there); then a
 * wait on the semaphore when nothing is finished and waits are counted,
 * else a yield */
void Object016c8208::collectFinished()
{
    Object016c81c0 *previous = 0;
    Object016c81c0 *task = pending.first;
    while (task) {
        Object016c81c0 *next = task->next;
        if (task->waitsFinished()) {
            pending.remove(previous, task);
            finished.append(task);
            break;
        }
        previous = task;
        task = next;
    }
    if (!finished.first && waits)
        sceKernelWaitSema(sema, 1, 0);
    else
        scePthreadYield();
}
