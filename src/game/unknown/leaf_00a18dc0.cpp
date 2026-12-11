/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ce208.h"

/* FUN_00a18dc0 empties the breakable's array of records and gives its block
 * back: the typed layer's clear() (tlg_game_array01343a80.h) over the
 * records, out of line: its three callers call it (0xa179fb, 0xa17de2,
 * 0xa26dbb, each on the array at +0x28 of the object at +0xa0 of the
 * progress). */
template void RefArray0134f620<Record016ce208>::clear();
