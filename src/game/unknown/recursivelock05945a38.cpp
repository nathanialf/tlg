/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_recursivelock.h"

/* The recursive lock's two members (tlg_game_recursivelock.h), in line at
 * every site of the base: no address of their own. */
void RecursiveLock05945a38::lock()
{
    const u64 thread = reinterpret_cast<u64>(scePthreadSelf());
    if (owner != thread) {
        scePthreadMutexLock(&mutex);
        owner = thread;
    }
    ++depth;
}

void RecursiveLock05945a38::unlock()
{
    --depth;
    if (depth == 0) {
        owner = 0;
        scePthreadMutexUnlock(&mutex);
    }
}
