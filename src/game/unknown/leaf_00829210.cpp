/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aeb28.h"

/* a graph added to the manager's array under the array's lock (`lock
 * cmpxchg [r15+0xb4]` at 0x829241, the array at `add r15, 0xa0`); the
 * append, 0x829810, is the shared array's over the graphs
 * (tlg_game_array.h), as 0x823e90 is over their nodes */
void Object016aeb28::FUN_00829210(Object016c7948 *path)
{
    paths.lock.lock();
    paths.push(Ref00503fb0<Object016c7948>(path));
    paths.lock.unlock();
}
