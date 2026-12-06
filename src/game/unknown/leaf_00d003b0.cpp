/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_sce_kernel.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_object016b9d90.h"

/* derived name: the entry of the worker threads (not traced) */
void *FUN_00d6d090(void *worker);

/* derived name: the next worker thread made on the worker, joinable, at
 * priority 0x228 with a stack of 512 KiB and a guard of 4 KiB, on cores 0
 * to 3, or 4 to 6 for the workers whose number has bit 2 set, and named
 * "workerThread<n>"; the worker given its handle and its number counted
 * from 1, and the count of the workers raised */
int Object016b9d90::startWorker(Worker00d003b0 *worker)
{
    const int index = workers;
    SceKernelSchedParam param;
    param.sched_priority = 0x228;
    pthread_attr_t attr;
    if (scePthreadAttrInit(&attr) != SCE_OK)
        return 0;
    scePthreadAttrSetdetachstate(&attr, PTHREAD_CREATE_JOINABLE);
    scePthreadAttrSetinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
    scePthreadAttrSetschedparam(&attr, &param);
    scePthreadAttrSetstacksize(&attr, 0x80000);
    scePthreadAttrSetguardsize(&attr, 0x1000);
    scePthreadAttrSetaffinity(&attr, (index & 4) ? 0x70 : 0xf);
    String01331840 name;
    FUN_01331840(&name, "workerThread%d", index);
    pthread_t thread;
    scePthreadCreate(&thread, &attr, FUN_00d6d090, worker, name.text);
    worker->number = index + 1;
    worker->thread = thread;
    __sync_fetch_and_add(&workers, 1);
    scePthreadAttrDestroy(&attr);
    return 1;
}
