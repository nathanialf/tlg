/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b6020.h"

// where the pool is null the reference is read again for its destructor (`lea r15, [r14+0x38]` above the test,
// `mov r12, [r15]` at 0xb44756): the test reads it as the pool, the release as the root class (AtomicRef0045c470)
Object016b6020::~Object016b6020()
{
    pool.shutdown();
}
