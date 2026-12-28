/* src/include/tlg_game_mutex00bed400.h: a mutex with a depth and its made
 * flag, 16 bytes (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_MUTEX00BED400_H
#define TLG_GAME_MUTEX00BED400_H

#include "tlg_types.h"
#include "tlg_sce_kernel.h"

/* derived names: a mutex with a depth at +0x8 and its made flag at +0xc,
 * 16 bytes: destroyed as Mutex013847e0 is (tlg_game_mutex.h), the depth
 * cleared after the flag (FUN_00bed400, FUN_00c9e2b0). Locked, the depth is 1; it is cleared before the unlock
 * (FUN_00a07910: `call scePthreadMutexLock; mov dword [rbx+0x18], 1` and
 * `mov dword [rbx+0x18], 0; call scePthreadMutexUnlock`) */
class Mutex00bed400 /* derived name */
{
  public:
    /* not made yet: the depth, the mutex and the flag cleared (0x1d88f7:
     * `mov dword [r14+0x18], 0; mov qword [r14+0x10], 0`, the flag in the
     * holder's 32-byte clear); the depth, the flag, then the mutex wherever
     * one is made alone (0xd0070f, 0x9c33a8, 0xc3667c, 0x1dd853). Defined in
     * the class's own file (mutex00bed400.cpp) and in line from the link on:
     * where the snoopers' mutex is made right after their constructor, the
     * mutex's address stands before the flag's (0xc33754, 0xc33758), which
     * the constructor in line in the holder's unit gives the other way round */
    Mutex00bed400();

    ~Mutex00bed400()
    {
        destroy();
    }

    /* a recursive (type 3) mutex under the name ("critsec", or the snoopers'
     * "_rb_snooper", 0xc3377b), unless it was made: the
     * flag is tested after its clear where the holder's store of the
     * pointer may alias it (0x1dd86f, 0xc36698) and the test is folded
     * where it may not (0x9c33bd, 0xd00724), so the flag is a plain word.
     * Answers as Mutex013847e0's does, 0 when it was made before or could not
     * be (0xc35d9b, 0xc35df9: "_animation"); the other makers do not ask */
    int create(const char *name = "critsec") /* derived name */
    {
        if (created)
            return 0;
        pthread_mutexattr_t attr;
        scePthreadMutexattrInit(&attr);
        scePthreadMutexattrSettype(&attr, 3);
        scePthreadMutexattrSetprotocol(&attr, 0);
        const int result = scePthreadMutexInit(&mutex, &attr, name);
        scePthreadMutexattrDestroy(&attr);
        created = result == 0;
        return created;
    }

    /* Defined in the class's own file as the constructor is: a mutex
     * destroyed and then deleted has its flag tested again in the delete,
     * also where the first test found it clear (0x90d135 goes to 0x90d162,
     * not past it) */
    void destroy(); /* derived name */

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
     * its own, after the flag's (0xbed442), and is kept, with the two before
     * it, in a lock deleted at once (0x9c2fab, then `call operator delete`
     * at 0x9c2fb5) */
    volatile int depth; /* +0x8 */
    int created;        /* +0xc */
};

#endif
