/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013d30f0.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16d3750 (tlg_game_object013d30f0.h): it stores the vtable and releases
 * the block of the array of ints at +0x18. The destructor is the class's key
 * function, so this file emits the vtable; the deleting one is the
 * compiler's. */
Object013d30f0::~Object013d30f0() {}

/* derived name: slot 2 (FUN_013ce230): 28 entries, all zero (the array's
 * resize, then the entries cleared). */
void Object013d30f0::reset()
{
    values.resize(28);
    for (unsigned i = 0; i < values.size(); i++)
        values[i] = 0;
}
