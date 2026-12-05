/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* FUN_013bdfe0: the pop of a function's stack of pending records (0x158-byte elements, four to a chunk)
 * (tlg_game_chunkstack.h's pop) kept as a function of its own in the
 * executable: the member instantiated here. */
template void ChunkStack<Pending016bb0c0, 4>::pop();
