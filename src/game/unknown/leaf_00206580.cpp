/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_table00205f60.h"

/* FUN_00206580 and FUN_00c51ca0: an entry taken out of the table by its key,
 * the second of a table of 64 buckets. */
// NONMATCHING: 257/261 each at the base's 961 bytes (rounds 2174E and 2176E). One instruction is left:
// the lock's reload (`mov rbx, [rbp-0x78]`) stands first in its block where the base has it at the
// lock (0x2066b7, 0xc51dd7): the register is read after the block, so the reload keeps the edge of 5
// to the block's exit that docs/DECISIONS-2.md D122's rule leaves alone.
template void Table00205f60<void *, 128>::remove(const char *key);
template void Table00205f60<void *, 64>::remove(const char *key);

/* FUN_013a9fe0: a table of 4096 buckets and 24-byte entries emptied. */
template void Table00205f60<u32, 4096>::clear();
