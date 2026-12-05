/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"

/* FUN_013be2e0: the recorder's logs' destroyTop (tlg_game_chunkstack.h:
 * the log on top destroyed, then popped; 0x658-byte logs, four to a chunk,
 * one chunk kept), kept as a function of its own in the executable: the
 * member instantiated here. */
template void ChunkStack<EventLog016bb578, 4, 1>::destroyTop();
