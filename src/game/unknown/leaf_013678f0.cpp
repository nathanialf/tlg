/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder013678f0.h"

/* derived name: both records reset, then both arrays emptied and their
 * blocks given back */
void Holder013678f0::reset()
{
    record220.reset();
    record2c0.reset();
    references.clear();
    pointers.clear();
}
