/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_creation.h"
#include "tlg_game_string01331840.h"
#include "tlg_sce_kernel.h"
#include "tlg_sce_system_service.h"

/* imports this unit alone calls (the names are the imports' verified NID
 * names; the parameters are read from the calls) */
extern "C" {
int sceSaveDataTerminate(void);
int scePthreadGetname(pthread_t thread, char *name);
char *strdup(const char *string);
}

/* derived name: the calling thread put to sleep for a time: a timer of
 * that time on the thread's queue and a wait of at most as long for its
 * event, or a plain sleep where the timer cannot be armed (in line here:
 * its locals take the top of the caller's frame, above the caller's own,
 * `[rbp-0x40]` the time, `[rbp-0x44]` the timeout) */
static inline void sleepFor(unsigned microseconds) /* derived name */
{
    SceKernelTimespec time;
    time.tv_sec = 0;
    time.tv_nsec = microseconds * 1000;
    SceKernelUseconds timeout = microseconds;
    SceKernelEqueue queue = D_16dc0a8;
    if (sceKernelAddHRTimerEvent(queue, 0, &time, 0) == 0) {
        SceKernelEvent event;
        int count = 0;
        sceKernelWaitEqueue(queue, &event, 1, &count, &timeout);
    } else {
        sceKernelUsleep(microseconds);
    }
}

/* derived name: the game restarted: the save data library shut down, then
 * the executable the calling thread is named after (/app0/<name>) loaded
 * again with the one argument "-reboot", tried again every 100 ms; it
 * does not return */
void FUN_00cff710() /* derived name */
{
    sceSaveDataTerminate();
    char *arguments[2] = {strdup("-reboot"), 0};
    for (;;) {
        char name[32];
        scePthreadGetname(scePthreadSelf(), name);
        String01331840 path;
        FUN_01331840(&path, "/app0/%s", name);
        sceSystemServiceLoadExec(path.text, arguments);
        sleepFor(100000);
    }
}
