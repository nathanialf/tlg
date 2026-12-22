/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mutex.h"

/* derived names: the destructor FUN_009f43e0 registers with __cxa_atexit for
 * its static object (lea at 0x9f4665): when the int at +0x14 is set, destroys
 * the mutex at +0x0 and clears both (tlg_game_mutex.h). Class unknown. */
Mutex013847e0::~Mutex013847e0()
{
    destroy();
}

/* the lock and the unlock (tlg_game_mutex.h) have no address in the
 * executable: the link inlines both at every use */
void Mutex013847e0::lock()
{
    const u64 thread = reinterpret_cast<u64>(scePthreadSelf());
    if (owner != thread) {
        scePthreadMutexLock(&mutex);
        owner = thread;
    }
    ++depth;
}

void Mutex013847e0::unlock()
{
    --depth;
    if (depth == 0) {
        owner = 0;
        scePthreadMutexUnlock(&mutex);
    }
}
