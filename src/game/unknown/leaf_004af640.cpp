/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"

/* FUN_004af640 appends a reference to a component to an array of them: the
 * typed layer's push() (tlg_game_array01343a80.h) over the components, out
 * of line: called from 6 sites in 4 functions (FUN_004ac3d0, FUN_008218b0,
 * FUN_00c573b0, the entity's destructor 0xc55550, which gives it the node's
 * array at +0x58 or its own local array, 0xc557e6); the body is FUN_001b59d0's
 * byte for byte. */
template void RefArray0134f620<Object01343880>::push(const Ref00503fb0<Object016b9108> &);
