/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae1c0.h"

/* FUN_00805800 empties Object016ae1c0's array of counted references at +0x348 and
 * gives its block back: the typed layer's clear() (tlg_game_array01343a80.h),
 * out of line: FUN_007ff680 and FUN_007f9b40 call it. */
template void RefArray0134f620<Reference008043f0>::clear();
