/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_memory.h"
#include "tlg_sce_kernel.h"

/* derived names: a thread of the sound runtime, 0x50 bytes, kept on a list
 * whose first record is the one at 0x5a8e0f8. Stopping it asks it to quit
 * and joins it when it runs, takes it off the list and zeroes it. */
struct Thread05a8e0f8 {
    void stop();

    pthread_t thread; /* +0x0 */
    u8 unknown8[0x38];
    u8 quit;      /* +0x40 */
    bool running; /* +0x41 */
    u8 unknown42[0x6];
    Thread05a8e0f8 *next; /* +0x48 */
};

extern Thread05a8e0f8 D_5a8e0f8;

inline void Thread05a8e0f8::stop()
{
    if (running) {
        quit = 1;
        scePthreadJoin(thread, 0);
        running = false;
    }
    for (Thread05a8e0f8 *link = &D_5a8e0f8; link; link = link->next) {
        if (link->next == this) {
            link->next = next;
            next = 0;
            break;
        }
    }
    clearMemory(this, sizeof(*this));
}

/* derived names: an event flag; destroying it deletes the kernel's and
 * zeroes the handle. */
struct EventFlag00f16450 {
    void destroy()
    {
        sceKernelDeleteEventFlag(handle);
        clearMemory(this, sizeof(*this));
    }

    SceKernelEventFlag handle;
};

/* derived names: the runtime's worker, 0xc8 bytes, which the pointer at
 * 0x5ace488 holds: its thread at +0x70 and the event flag that wakes it. */
struct Worker05ace488 {
    u8 unknown0[0x70];
    Thread05a8e0f8 thread;  /* +0x70 */
    EventFlag00f16450 wake; /* +0xc0 */
};

extern Worker05ace488 *D_5ace488;

/* derived name: the worker shut down when there is one: told to quit and
 * woken, its thread stopped, its event flag destroyed, the worker zeroed
 * and the pointer cleared; returns 0. */
int FUN_00f16450() /* derived name */
{
    if (D_5ace488 != 0) {
        D_5ace488->thread.quit = 1;
        sceKernelSetEventFlag(D_5ace488->wake.handle, 1);
        D_5ace488->thread.stop();
        D_5ace488->wake.destroy();
        clearMemory(D_5ace488, sizeof(Worker05ace488));
        D_5ace488 = 0;
    }
    return 0;
}
