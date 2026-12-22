/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_table01352a50.h"

/* FUN_0135fae0: clear() of the table of 1,024 buckets
 * (tlg_game_table01352a50.h), out of line: its callers call it, the
 * table's destructor in GameCamera's (0x6350f3), FUN_00635fb0 (a tail
 * jump at 0x6364d6) and FUN_0063fe70 */
template void NameTable<TableEntry01352a50, 1024>::clear();
