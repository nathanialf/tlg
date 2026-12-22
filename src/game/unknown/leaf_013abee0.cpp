/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_element013abee0.h"

/* FUN_013abee0: the emptying of the array to a given capacity
 * (tlg_game_array.h's clear(size)), out of line: each element's inner
 * block given back (the release inlined), the count cleared, the block
 * reallocated to the capacity. Called at 0xca2f37 (leaf_00ca2e40.cpp) and
 * 0xd9020d. */
template void Array05943280<Element013abee0>::clear(unsigned);
