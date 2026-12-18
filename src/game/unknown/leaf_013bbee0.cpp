/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d27b8.h"

/* derived name: a new SwingCommonParam handed to the world: a counted
 * reference to it appended to the world's "references" under their lock
 * (the append FUN_0138e360 called with a temporary reference, released
 * before the lock is given back); the twin of FUN_00829210
 * (leaf_00829210.cpp) */
void FUN_013bbee0(World05938c40 *world, Object016d27b8 *param)
{
    world->references.lock.lock();
    world->references.add(Ref00503fb0<Object016b9108>(param));
    world->references.lock.unlock();
}
