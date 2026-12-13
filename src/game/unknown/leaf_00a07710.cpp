/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00a073a0.h"

/* FUN_00a07710 empties the holder's array of counted references at +0x10
 * and gives its block back: the typed layer's clear()
 * (tlg_game_array01343a80.h), out of line: its callers call it (0xa074d3 in
 * FUN_00a073e0, 0x133fdd9 in FUN_0133fcb0). */
template void RefArray0134f620<Value00a07710>::clear();
