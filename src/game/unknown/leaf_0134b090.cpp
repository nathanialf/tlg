/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_state0134b090.h"

/* FUN_0134b090: the part constructed first (FUN_0134af20, a call), then the
 * fields cleared and the part reset again: the float to -1, the reference
 * emptied by compare-and-swap */
State0134b090::State0134b090()
{
    unknown0 = 0;
    unknown8 = 0;
    part10.reset();
}
