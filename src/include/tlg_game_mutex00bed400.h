/* src/include/tlg_game_mutex00bed400.h: a mutex with a depth and its made
 * flag, 16 bytes (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_MUTEX00BED400_H
#define TLG_GAME_MUTEX00BED400_H

#include "tlg_types.h"
#include "tlg_sce_kernel.h"

/* derived names: a mutex with a depth at +0x8 and its made flag at +0xc,
 * 16 bytes: destroyed as Mutex013847e0 is (tlg_game_mutex.h), the depth
 * cleared after the flag (FUN_00bed400, FUN_00c9e2b0); how it is made and
 * locked is not traced */
class Mutex00bed400 /* derived name */
{
  public:
    ~Mutex00bed400()
    {
        destroy();
    }

    void destroy() /* derived name */
    {
        if (created) {
            scePthreadMutexDestroy(&mutex);
            mutex = 0;
            created = 0;
            depth = 0;
        }
    }

  private:
    pthread_mutex_t mutex; /* +0x0 */
    /* volatile: the lock's depth, shared between threads as
     * Mutex013847e0's is (tlg_game_mutex.h); its clear here is a store of
     * its own, after the flag's (0xbed442) */
    volatile int depth; /* +0x8 */
    int created;        /* +0xc */
};

#endif
