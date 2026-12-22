/* src/include/tlg_game_recursivelock.h: the game's recursive lock over a
 * mutex (the objects at 0x5945a38 hold one at +0x201028, every type one at
 * +0x90) and the lock held for a scope. derived names throughout. */
#ifndef TLG_GAME_RECURSIVELOCK_H
#define TLG_GAME_RECURSIVELOCK_H

#include "tlg_sce_kernel.h"
#include "tlg_types.h"

/* the recursive lock (unless the calling thread already owns it, locks the
 * mutex and becomes the owner; then counts one more level; the last unlock
 * clears the owner and unlocks the mutex) */
struct RecursiveLock05945a38 { /* derived name */

    void lock()
    {
        const u64 thread = reinterpret_cast<u64>(scePthreadSelf());
        if (owner != thread) {
            scePthreadMutexLock(&mutex);
            owner = thread;
        }
        ++depth;
    }

    void unlock()
    {
        --depth;
        if (depth == 0) {
            owner = 0;
            scePthreadMutexUnlock(&mutex);
        }
    }

    pthread_mutex_t mutex; /* +0x0 */
    /* volatile: the state the recursive lock shares between threads, as
     * FUN_00ea2bd0's (cookbook 1205): the owner is compared with the calling
     * thread before the mutex is held (the base reads it into a register of
     * its own), the depth tested again after its decrement. The owner is
     * the thread's id held as a number, as Mutex013847e0's
     * (tlg_game_mutex.h). */
    u64 volatile owner; /* +0x8 */
    volatile int depth; /* +0x10 */
};

/* the lock held for a scope (0xcb8281: the lock's address kept for the
 * unlock at 0xcb8474) */
class ScopedLock05945a38 /* derived name */
{
  public:
    ScopedLock05945a38(RecursiveLock05945a38 *held) : lock(held)
    {
        lock->lock();
    }

    ~ScopedLock05945a38()
    {
        lock->unlock();
    }

  private:
    RecursiveLock05945a38 *lock;
};

#endif
