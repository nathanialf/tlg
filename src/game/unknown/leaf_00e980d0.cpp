/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be3a8.h"
#include "tlg_types.h"

void FUN_00d6e9b0(Object00d6eeb0 *self); /* derived name */

/* the first word of each level cleared, last first (the level count at
 * +0x58 times the count at +0x60); the class's layout is
 * tlg_game_object016be3a8.h's (round 1210B: the levels and their counts are
 * Object00d6eeb0's own fields) */
Object016be3a8::~Object016be3a8()
{
    Level00d6eeb0 *all = levels;
    for (int i = unknown60 * levelCount - 1; i >= 0; --i)
        all[i].data = 0;
}
