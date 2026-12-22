/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_table0134fb80.h"

/* FUN_007f3af0: the entry of a key taken out of a table of objects under
 * strings (the demo manager's at +0x130, 0x7f17ea). */
// NONMATCHING: Pool00205f60::release stays a call: the base has it in line here (0x7f3dd5) and in
// FUN_0134fb80 (0x134fe68), two users of one instance; its cost is 370 against the threshold 225 (round
// 2202B). With it in line 354/357 at the base's 1314 bytes, the stack guard's reload left (0x7f3fe7:
// FUN_00206580's class, docs/DECISIONS-2.md D122)
template void Table00205f60<AtomicRef0045c470<Object016b9108>, 128>::remove(const char *key);
