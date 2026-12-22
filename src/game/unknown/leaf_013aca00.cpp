/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_table01352a50.h"

/* FUN_013aca00: clear() of the table of 32 buckets
 * (tlg_game_table01352a50.h), out of line: its callers call it, the
 * snooper set's reset and the table's destructor in the set's destructor
 * (leaf_00ca7660.cpp: 0xca7684, 0xca7717) and the same reset held in line
 * at 0xc38eb8 */
template void NameTable<TableEntry01352a50, 32>::clear();
