/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_step00fb5c50.h"

/* derived name: the holder's target, a reference to it held while it is
 * read. It has no address of its own: the link takes it in line, and its
 * caller tests the answer once more after the reference is dropped (`test
 * r15, r15` at 0x13e2266), as Body0059d4e0::currentTarget's callers do */
StepTarget00fb5c50 *StepHolder00fb5c50::target() const
{
    const AtomicRef0045c470<StepTarget00fb5c50> target(target160);
    return target.get();
}
