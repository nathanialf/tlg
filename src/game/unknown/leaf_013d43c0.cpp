/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_blend013d43c0.h"

/* derived names: moves the four blends of the holder's first record toward
 * the target's values by the eased weight of the time and gives their
 * current values (blendRecord013d43c0); one direct caller, FUN_00f602f0.
 * The classes are not traced. */
void FUN_013d43c0(Result013d43c0 *result, const Target013d43c0 *target, Holder013d43c0 *holder,
                  const float &time) /* derived name */
{
    blendRecord013d43c0(result, target, holder, time);
}
