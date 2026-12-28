/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mutex00bed400.h"

/* derived name: not made yet: the depth, the flag, then the mutex. The link
 * holds it in line in every constructor that has one; the executable has no
 * copy of its own */
Mutex00bed400::Mutex00bed400() : depth(0), created(0)
{
    mutex = 0;
}

void Mutex00bed400::destroy()
{
    if (created) {
        scePthreadMutexDestroy(&mutex);
        mutex = 0;
        created = 0;
        depth = 0;
    }
}
