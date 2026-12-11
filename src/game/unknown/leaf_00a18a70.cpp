/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object016ce240.h"

/* derived names: sets the count of the game progress's "condorEatenBarrels" (the array of ints at
 * +0x88) when it differs and clears the elements (tlg_game_array.h's resize constructs
 * nothing for an int); called once, by FUN_001b2f50 */
void Object016ce240::FUN_00a18a70(unsigned count) /* derived name */
{
    if (condorEatenBarrels.size() == count)
        return;
    condorEatenBarrels.resize(count);
    for (unsigned i = 0; i < condorEatenBarrels.size(); ++i)
        condorEatenBarrels[i] = 0;
}
