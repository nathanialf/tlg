/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object016ce308.h"

/* derived names: makes the perpetual data's "condorEatenBarrels" (the array
 * of ints at +0xe8) `count` zeros when its count differs (the array made
 * that size, then each element cleared, the count and the block read again
 * at each one); called by FUN_001b3180. */
void Object016ce308::FUN_00a1c8e0(unsigned count) /* derived name */
{
    if (condorEatenBarrels.size() != count) {
        condorEatenBarrels.resize(count);
        for (unsigned i = 0; i < condorEatenBarrels.size(); ++i)
            condorEatenBarrels[i] = 0;
    }
}
