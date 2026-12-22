/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00aabe40.h"

/* FUN_00ab2a90: an interest object's reference appended to the array at
 * +0xa0 of the links (tlg_game_array01343a80.h's typed layer; the body is
 * FUN_001b59d0's byte for byte). Called from 2 sites in 2 functions
 * (FUN_00aa55a0, FUN_00aaba60: under the array's lock). */
template void RefArray0134f620<Object00aabe40>::push(const Ref00503fb0<Object00aabe40> &);
