/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016a7620.h"

/* derived names: FUN_007266b0 empties an array of counted references to
 * messages and gives its block back: the typed layer's clear()
 * (tlg_game_array01343a80.h), out of line, called by FUN_013665e0 for the two
 * arrays FUN_0071f220 appends messages to (0x71f842, 0x71f87c). */
template void RefArray0134f620<Object016a7620>::clear();
