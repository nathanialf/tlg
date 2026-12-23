/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_table00205f60.h"

/* FUN_00206580 and FUN_00c51ca0: an entry taken out of the table by its key,
 * the second of a table of 64 buckets. */
template void Table00205f60<void *, 128>::remove(const char *key);
template void Table00205f60<void *, 64>::remove(const char *key);

/* FUN_013a9fe0: a table of 4096 buckets and 24-byte entries emptied. */
template void Table00205f60<u32, 4096>::clear();
