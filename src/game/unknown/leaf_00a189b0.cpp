/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object016ce240.h"

/* derived names: sets the count of the game progress's "hungryEvent" (the array of ints at
 * +0x70) when it differs and clears the elements (tlg_game_array.h's resize constructs
 * nothing for an int), as FUN_00a18a70 does for its array at +0x88; called
 * once, by FUN_001b37c0 */
void Object016ce240::FUN_00a189b0(unsigned count) /* derived name */
{
    if (hungryEvent.size() == count)
        return;
    hungryEvent.resize(count);
    for (unsigned i = 0; i < hungryEvent.size(); ++i)
        hungryEvent[i] = 0;
}
