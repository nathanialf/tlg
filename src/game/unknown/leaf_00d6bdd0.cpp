/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016c8208.h"

// NONMATCHING: 49/152: the base loads the job's kind (+0x80) into edx before
// the state and compares the register (`mov edx, [rbx+0x80]` ... `cmp edx, 3`);
// here the kind's load folds into `cmp dword ptr [rbx+0x80], 3` after the state.
// A volatile kind gives the base's form, but no read of the kind twice with
// nothing between was found (0xd6b600 reloads it at 0xd6b64d after storing 3 at
// 0xd6b633 past a thread-local store that may alias), and 0xd6b750 folds the
// state's compare (0xd6b96e), so neither field is volatile (round 1102S).
void Object016c8208::reapJobs()
{
    Job00d6bce0 *previous = 0;
    Job00d6bce0 *next;
    for (Job00d6bce0 *job = jobs.first; job; job = next) {
        next = job->next;
        {
            Ref00503fb0<Job00d6bce0> held(job);
        }
        if (job->finished())
            jobs.remove(previous, job);
        else
            previous = job;
    }
    if (jobs.first)
        scePthreadYield();
    if (waits)
        sceKernelWaitSema(sema, 1, 0);
}
