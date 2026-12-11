/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object016ce308.h"

/* derived names: sets the count of the perpetual data's "condorTouched" (the array of ints at
 * +0x100) when it differs and clears the elements, as FUN_00a189b0 does for its array at
 * +0x70 (tlg_game_array.h's resize constructs nothing for an int); called
 * once, by FUN_001b34b0 */
void Object016ce308::FUN_00a1ca80(unsigned count) /* derived name */
{
    if (condorTouched.size() == count)
        return;
    condorTouched.resize(count);
    for (unsigned i = 0; i < condorTouched.size(); ++i)
        condorTouched[i] = 0;
}
