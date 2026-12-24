/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7d80.h"

/* FUN_002bb680 appends a reference to a value to a group's array of them:
 * the typed layer's push() (tlg_game_array01343a80.h) over the values, out of
 * line: called from 10 sites in 3 functions (FUN_002a8f50, FUN_002b67a0,
 * FUN_002c26c0). The class is read at the first, which hands it the arrays at
 * +0x28 and +0x40 of the group (0x2a910b, 0x2a9212) and a new object of the
 * type D_57cb368 points to (0x2a9117). */
template void RefArray0134f620<Object016a7d48>::push(const Ref00503fb0<Object016b9108> &);
