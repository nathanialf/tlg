/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record01373de0.h"

/* the element, Entry008edca0, is the named lists' (tlg_game_record01373de0.h:
 * FUN_008e6d10 and FUN_008ed120 copy one at 0x8e768a and 0x8ed4b1) */

/* FUN_008edca0: the locked array copied: each name's count raised as it is
 * copied. Its callers reach the base-object constructor (C2: the unit's
 * complete-object one is replaced by it, as FUN_004cdb70's), so the row
 * names C2 now that FUN_008ed120 calls it (round 1266C: C1 left beside it
 * became a jump to C2 in the module) */
template Array01343a80<Entry008edca0>::Array01343a80(const Array01343a80<Entry008edca0> &);
