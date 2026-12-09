/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016c8208.h"

/* slot 16 (0xd6bdd0): every finished task (Object016c81c0::finished(), its
 * mode, volatile in the task's model, loaded before the count: `mov edx,
 * [rbx+0x80]`) taken off the run list, each held for a moment first; a
 * yield while tasks are left, then the wait on the semaphore at +0x1b0 when
 * the flag at +0x110 is set (round 1625D: equal with the tasks' one model) */
void Object016c8208::reapJobs()
{
    Object016c81c0 *previous = 0;
    Object016c81c0 *next;
    for (Object016c81c0 *task = jobs.first; task; task = next) {
        next = task->next;
        {
            Ref00503fb0<Object016c81c0> held(task);
        }
        if (task->finished())
            jobs.remove(previous, task);
        else
            previous = task;
    }
    if (jobs.first)
        scePthreadYield();
    if (waits)
        sceKernelWaitSema(sema, 1, 0);
}
