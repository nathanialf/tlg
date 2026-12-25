/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_table00205f60.h"

/* FUN_007f3430: a name put under a key: the entry is 0x18 bytes, the name at
 * +0xc (0x7f3962 to 0x7f39b8), empty before the pool's lock is given back
 * (0x7f3948). Object016ae088's constructor puts the three characters' stands
 * under their names with it (tlg_game_object016ae088.h, +0x570) */
// NONMATCHING: 1700 bytes for 1714, 389 of 413 instructions aligned with registers masked, 102/424 as
// they stand (round 2488S). Left: registers from the entry on: the base spills the table and keeps the
// heap set aside in a register (0x7f3584, 0x7f3596), here the other way round; its frame is 0x98 against
// 0x88. FUN_00205f60's add differs in the same way
template void Table00205f60<Name, 128>::add(const char *key, Name value);
