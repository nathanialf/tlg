/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* FUN_013bde50: the pop of the stacks of declared types
 * (tlg_game_chunkstack.h's pop, 24-byte elements, four to a chunk) kept as a
 * function of its own in the executable: the member instantiated here.
 * The stack of loops (the same element size and chunk) calls the same
 * address. */
template void ChunkStack<Slot016bb0c0, 4>::pop();
