/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_table01352a50.h"

/* FUN_0072d130: remove() of the table of 32 buckets
 * (tlg_game_table01352a50.h) by a name's index and its hash, out of line:
 * called from 0x72c781, 0x72c865 and 0x72c95e, the index given for both.
 * The table's owner is not traced. */
template void NameTable<TableEntry01352a50, 32>::remove(unsigned, unsigned);
