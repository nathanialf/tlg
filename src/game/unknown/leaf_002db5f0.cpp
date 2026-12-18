/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record002db4b0.h"

/* FUN_002db5f0: the record put first (FUN_002d4c70 at 0x2d67a9 and
 * 0x2d67f5): appended when the array is empty (the tail jump to
 * FUN_002db4b0), otherwise the records moved up one and the first slot
 * copy-constructed */
template void Array05943280<Record002db4b0>::pushFrontConstructed(const Record002db4b0 &);
