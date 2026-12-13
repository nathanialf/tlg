/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2b90.h"

// where the pool is null the reference is read again for its destructor (`lea r15, [r14+0x268]` above the test):
// the test reads it as the pool, the release as the root class (AtomicRef0045c470)
Object016b2b90::~Object016b2b90()
{
    pool.shutdown();
}
