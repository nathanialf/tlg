/* src/include/tlg_game_recursivelock.h: the game's recursive lock over a
 * mutex (the objects at 0x5945a38 hold one at +0x201028, every type one at
 * +0x90) and the lock held for a scope. derived names throughout. */
#ifndef TLG_GAME_RECURSIVELOCK_H
#define TLG_GAME_RECURSIVELOCK_H

#include "tlg_sce_kernel.h"
#include "tlg_types.h"

/* the recursive lock (unless the calling thread already owns it, locks the
 * mutex and becomes the owner; then counts one more level; the last unlock
 * clears the owner and unlocks the mutex). The two members are defined in a
 * unit of their own (recursivelock05945a38.cpp) and are in line in the base
 * all the same, put there by the link: a unit that takes the lock sees two
 * calls, and keeps what it knows of its own locals over them (the name of a
 * command on the stack: 0xa0cc26 to 0xa0cd53, 0x75b100 to 0x75b25d, 0x75b7e6
 * to 0x75b981), where the volatile stores below would have it read again */
struct RecursiveLock05945a38 { /* derived name */

    void lock();
    void unlock();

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
