/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_table00205f60.h"

/* FUN_013aa3d0: the number kept under a string, of a table of 4096 buckets
 * and 24-byte entries (the value at +0xc, 0x13aa612), called by FUN_00c6a980
 * and FUN_00c6aff0 over the table FUN_013a9fe0 empties; both use the answer
 * (0xc6ac72). */
template int Table00205f60<u32, 4096>::find<u32>(const char *key, u32 *found);
