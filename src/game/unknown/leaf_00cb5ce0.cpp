/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_module00cb57e0.h"

/* FUN_00cb5ce0: one user of the object less, under the pool's mutex; the
 * last moves it from the objects in use (the last one put in its place) to
 * those given back. derived name */
void FUN_00cb5ce0(Pool00cb5ce0 *pool, ModuleHandle00cb57e0 *item)
{
    pool->mutex.lock();
    if (item->users > 0 && --item->users == 0) {
        pool->used.removeSwap(pool->used.indexOf(item));
        pool->freed.push(item);
    }
    pool->mutex.unlock();
}
