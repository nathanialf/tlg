/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object016ce308.h"

/* derived names: sets the count of the perpetual data's "condorUsedPeepHole" (the array of ints at
 * +0xd0) when it differs and clears the elements, as FUN_00a189b0 does for its array at
 * +0x70 (tlg_game_array.h's resize constructs nothing for an int); called
 * once, by FUN_001b3360 */
void Object016ce308::FUN_00a1c9b0(unsigned count) /* derived name */
{
    if (condorUsedPeepHole.size() == count)
        return;
    condorUsedPeepHole.resize(count);
    for (unsigned i = 0; i < condorUsedPeepHole.size(); ++i)
        condorUsedPeepHole[i] = 0;
}
