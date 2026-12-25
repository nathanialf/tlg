/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_table00205f60.h"

/* FUN_00205f60: a pointer put under a string: one instance for every table of
 * pointers of 128 buckets (called at 0x2053b3 and 0x6373b8 among others). */
// NONMATCHING: 1,556 bytes of 1,567, 263 of 370 instructions aligned with registers compared (round 2478S); first
// difference the frame, 0x88 for 0x98 (0x205f6d). Not worked yet.
template void Table00205f60<void *, 128>::add(const char *key, void *value);
