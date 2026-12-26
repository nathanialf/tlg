/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0136b4f0.h"

/* derived name: whether the side's weight is in range and its target is set
 * and counts. The base keeps no copy of its own (config/inlined.base.txt) */
bool Side0136b4f0::active() const
{
    return isInRange(weight, 0.0f, 1.0f) && target && target->unknown30 != 0;
}
