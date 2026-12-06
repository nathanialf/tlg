/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_sce_kernel.h"
#include "tlg_game_object016b9d90.h"

/* the entry of the game's threads (leaf_00d6db10.cpp) */
void *FUN_00d6db10(ThreadStart00d6db10 *start);

/* derived name: a detached thread made to run the function with the
 * argument through the game's thread entry, with the stack size, the
 * priority and the name given and a guard of 4 KiB; its start kept in the
 * array at +0x130, or deleted when the thread cannot be made (then 0) */
// NONMATCHING: 113/115, size equal: the base reloads the name (r8, [rbp-0x50]) before the entry's
// `lea rdx` for scePthreadCreate, this build after it; the entry typed void *(void *) gives the same
pthread_t Object016b9d90::createThread(unsigned stackSize, void (*function)(void *argument),
                                       void *argument, int priority, const char *name)
{
    ThreadStart00d6db10 *start = new ThreadStart00d6db10(function, argument);
    pthread_attr_t attr;
    scePthreadAttrInit(&attr);
    SceKernelSchedParam param;
    param.sched_priority = priority;
    scePthreadAttrSetdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    scePthreadAttrSetinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
    scePthreadAttrSetschedparam(&attr, &param);
    scePthreadAttrSetstacksize(&attr, stackSize);
    scePthreadAttrSetguardsize(&attr, 0x1000);
    pthread_t thread;
    const int error = scePthreadCreate(
        &thread, &attr, reinterpret_cast<void *(*)(void *)>(FUN_00d6db10), start, name);
    scePthreadAttrDestroy(&attr);
    if (error) {
        delete start;
        return 0;
    }
    threads.push(start);
    return thread;
}
