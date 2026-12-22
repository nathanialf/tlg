/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_table00205f60.h"

/* FUN_01343380: the value kept under a string: one instance for every table
 * of pointers of 128 buckets, called by eight functions over their own tables
 * (0x205011, 0x63738b, 0x63a972, 0xafb0c1, 0xc1b496, 0xc1c2e7, 0xc6ccb1,
 * 0xc6fd85 among the 13 sites). */
template int Table00205f60<void *, 128>::find<void *>(const char *key, void **found);
