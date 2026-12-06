/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_blend013d43c0.h"

/* derived name: the holder of FUN_013d43c0's copy: the same fields (the two
 * functions are equal byte for byte but for their addresses). Not traced. */
struct Holder0147ac80 : Holder013d43c0 { /* derived name */
};

/* derived names: moves the four blends of the holder's first record toward
 * the target's values by the eased weight of the time and gives their
 * current values (blendRecord013d43c0), as FUN_013d43c0 does. */
void FUN_0147ac80(Result013d43c0 *result, const Target013d43c0 *target, Holder0147ac80 *holder,
                  const float &time) /* derived name */
{
    blendRecord013d43c0(result, target, holder, time);
}
