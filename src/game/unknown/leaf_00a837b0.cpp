/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b2430.h"

/* FUN_00a837b0 empties an array of counted references to Object016b2430
 * and gives its block back: the typed layer's clear()
 * (tlg_game_array01343a80.h) over that class, out of line: called from 2
 * sites, both in Object016b2468's destructor (0xa7e754 on the array at
 * +0x78, 0xa7e763 on the one at +0x90), which then destroys the arrays with
 * the shared destructor 0x134f620. */
template void RefArray0134f620<Object016b2430>::clear();
