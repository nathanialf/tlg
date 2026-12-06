/* src/include/tlg_game_mutex00bed400.h: a mutex with a depth and its made
 * flag, 16 bytes (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_MUTEX00BED400_H
#define TLG_GAME_MUTEX00BED400_H

#include "tlg_types.h"
#include "tlg_sce_kernel.h"

/* derived names: a mutex with a depth at +0x8 and its made flag at +0xc,
 * 16 bytes: destroyed as Mutex013847e0 is (tlg_game_mutex.h), the depth
 * cleared after the flag (FUN_00bed400, FUN_00c9e2b0); how it is made is
 * not traced. Locked, the depth is 1; it is cleared before the unlock
 * (FUN_00a07910: `call scePthreadMutexLock; mov dword [rbx+0x18], 1` and
 * `mov dword [rbx+0x18], 0; call scePthreadMutexUnlock`) */
class Mutex00bed400 /* derived name */
{
  public:
    /* not made yet: the depth, the mutex and the flag cleared (0x1d88f7:
     * `mov dword [r14+0x18], 0; mov qword [r14+0x10], 0`, the flag in the
     * holder's 32-byte clear) */
    Mutex00bed400() : mutex(0), depth(0), created(0) {}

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

    void lock()
    {
        scePthreadMutexLock(&mutex);
        depth = 1;
    }

    void unlock()
    {
        depth = 0;
        scePthreadMutexUnlock(&mutex);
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
