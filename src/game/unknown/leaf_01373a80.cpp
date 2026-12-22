/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"

/* FUN_01373a80: the impulses' records of Object016b02e0 emptied and their
 * array's capacity set (each record destroyed: the pair by FUN_01367090,
 * then the Name at +0x4, then the one at +0x0; the count cleared, the block
 * reallocated where the capacity differs). Called by the constructor
 * FUN_008d19c0 and by FUN_008d9620 */
template void Array05943280<Entry016b02e0_b0>::clear(unsigned);
