/* src/include/tlg_sndx_thread.h: a thread of the sound runtime (game
 * region, the sndx runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md), the
 * first 0x50 bytes of the runtime's worker and of its audio output. Every
 * name here is derived. */
#ifndef TLG_SNDX_THREAD_H
#define TLG_SNDX_THREAD_H

#include "tlg_game_memory.h"
#include "tlg_sce_kernel.h"
#include "tlg_types.h"

/* derived names: a thread of the sound runtime, 0x50 bytes, kept on a list
 * whose first record is the one at 0x5a8e0f8. Stopping it asks it to quit
 * and joins it when it runs, takes it off the list and zeroes it. */
struct Thread05a8e0f8 {
    void stop();

    pthread_t thread; /* +0x0 */
    u8 unknown8[0x38];
    /* +0x40. volatile: the thread polls it while another thread sets it to
     * stop it (the shutdowns' first store of it stays before the flag's
     * read, 0xec610d) */
    volatile u8 quit;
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

#endif
