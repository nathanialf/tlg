/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be490.h"
#include "tlg_sce_kernel.h"

/* derived name: the work over the six arrays (FUN_00e9e360): their counts
 * read into locals the parts share, up to four jobs (one fewer than the
 * five counts' total, none for a caller that asks for one thread) each
 * handed a copy of the task, this thread's own part, a wait (a yield
 * between looks) until every part has counted itself finished, and the
 * counts cleared */
// NONMATCHING: single-unit 98/133, in a mini with leaf_00ea2e70.cpp 102/133, 621 bytes as the base: the task's first stores (its zero, vptr and object, the
// count of finished parts) scheduled after the job count's selects where the base has them between the clamp's
// compare and its cmov (the task built before the count: worse, the counts reloaded); the jobs' function a GOT
// load until leaf_00ea2e70.cpp is in the module; the group's ids loaded +0x1c first (open,
// tlg_game_job00d680b0.h) and the release's -1 in edx (FUN_00ce5e60's residual)
void FUN_00e9a380(Object016be490 *self, int parallel) /* derived name */
{
    int count418 = self->array418.size();
    int count430 = self->array430.size();
    int count448 = self->array448.size();
    int count490 = self->array490.size();
    int count460 = self->array460.size();
    int count478 = self->array478.size();
    const int total = count418 + count430 + count448 + count490 + count460;
    const int extra = total - 1 < 4 ? total - 1 : 4; /* the parts besides this thread's */
    int jobs = total > 0 ? extra : 0;
    if (!parallel)
        jobs = 0;
    volatile int finished = -1; /* volatile: the parts' threads raise it while this one waits */
    Object016d3408 task(self, &count418, &count430, &count448, &count490, &count460, &count478,
                        &finished);
    if (jobs > 0) {
        JobDescriptor00d680b0 descriptor(FUN_00ea2e70, 0);
        for (int i = 0; i < jobs; ++i) {
            Job00d680b0 *job = FUN_00d680b0(descriptor);
            Object016d3408 *copy = new (job->space()) Object016d3408(task);
            job->attach(copy);
            job->release();
        }
    }
    FUN_00e9e360(self, &task);
    __sync_synchronize();
    while (finished != jobs) {
        scePthreadYield();
        __sync_synchronize();
    }
    self->array418.removeAll();
    self->array430.removeAll();
    self->array448.removeAll();
    self->array490.removeAll();
    self->array460.removeAll();
    self->array478.removeAll();
}
