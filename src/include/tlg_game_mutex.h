/* src/include/tlg_game_mutex.h: the game's mutex wrapper. derived names. The
 * mutex at +0x0, its owner at +0x8 and depth at +0x10 (a recursive lock),
 * and, at +0x14, whether it was created; the destructor (leaf_013847e0.cpp)
 * destroys a created mutex and clears both. */
#ifndef TLG_GAME_MUTEX_H
#define TLG_GAME_MUTEX_H

#include "tlg_types.h"

#include "tlg_sce_kernel.h"

class Mutex013847e0 /* derived name */
{
  public:
    /* not yet made: the owner, the depth and the flag cleared, then the
     * mutex (FUN_009f43e0's static mutexes at 0x5823570 and 0x5823588:
     * `mov qword [+0x8], 0; mov dword [+0x10], 0; mov dword [+0x14], 0;
     * mov qword [+0x0], 0`, 0x9f4676 to 0x9f4695) */
    Mutex013847e0() : owner(0), depth(0), created(0)
    {
        mutex = 0;
    }

    ~Mutex013847e0();

    /* when the mutex was made, destroys it and clears it and the flag
     * (the destructor's body, leaf_013847e0.cpp; FUN_00bed400 and
     * FUN_00a43ff0 call it in their destructors' bodies too) */
    void destroy() /* derived name */
    {
        if (created) {
            scePthreadMutexDestroy(&mutex);
            mutex = 0;
            created = 0;
        }
    }

    /* makes the recursive (type 3) mutex under the name once: 0 when it was
     * already made, else whether it was made now (0xcd8e20, twice) */
    int create(const char *name) /* derived name */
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

    /* unless the calling thread already owns it, locks the mutex and
     * becomes the owner; then counts one more level (the file system's
     * handle pool, 0xe5bb5e). Both are out of line (leaf_013847e0.cpp) and
     * inlined by the link: FUN_00cbc5a0's copied name is read again after
     * the unlock (`mov ebx, [rbp-0x38]; test ebx, ebx` at 0xcbc7da) and kept
     * in a register on the early return (`mov eax, ebx` at 0xcbc7ed), so the
     * unlock with its test was one call when the unit was compiled, and
     * FUN_00c89a10 ends in a jump to the import (0xc89b5f), so the scope
     * lock below was in line */
    void lock();

    /* one level less; the last clears the owner and unlocks the mutex */
    void unlock();

  private:
    pthread_mutex_t mutex;
    /* volatile: shared between threads as RecursiveLock05945a38's are
     * (tlg_game_object05945a38.h): the owner compared before the mutex is
     * held, the depth tested again after its decrement (0xe5bbbc). */
    /* the owning thread's id held as a number (a pointer's compare is
     * guessed unequal, 20 of 32, and the allocator then keeps the lock's
     * address in a register up to the count: FUN_00cb7f50 spills it where it
     * is formed, 0xcb7fb0, as 34 of the executable's 49 such sites do) */
    u64 volatile owner; /* +0x8 */
    volatile int depth; /* +0x10 */
    int created;        /* +0x14 */
};

/* derived name: the mutex held for a scope: locked when it is made and
 * unlocked when it goes, after the scope's later locals (FUN_00c633b0: the
 * lock before its two names are copied, the unlock after they are
 * released, 0xc6340b to 0xc63953) */
class MutexLock013847e0 /* derived name */
{
  public:
    explicit MutexLock013847e0(Mutex013847e0 &mutex) : mutex(mutex)
    {
        mutex.lock();
    }

    ~MutexLock013847e0()
    {
        mutex.unlock();
    }

  private:
    Mutex013847e0 &mutex;
};

/* derived names: a mutex and a word set while it is held (the lock of the
 * record's list at +0xb0, leaf_00908b80.cpp; of the game's list of
 * emitters at +0xf0, 0xe873b6 to 0xe873c6 and 0xe874fd to 0xe8750b; as
 * leaf_00cb5f90.cpp's) */
struct Lock00911230 { /* derived name */

    void lock() /* derived name */
    {
        scePthreadMutexLock(&mutex);
        busy = 1;
    }

    void unlock() /* derived name */
    {
        busy = 0;
        scePthreadMutexUnlock(&mutex);
    }

    pthread_mutex_t mutex; /* +0x0 */
    int busy;              /* +0x8 */
};

#endif
