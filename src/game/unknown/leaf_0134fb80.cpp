/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_table0134fb80.h"

/* FUN_0134fb80: a table of objects under strings emptied (the demo
 * manager's at +0x130 and +0x9a8, the camera manager's at +0x978,
 * Object016cabc8's at +0x10). */
// NONMATCHING: Pool00205f60::release stays a call (leaf_007f3af0.cpp's note). With it in line 281/285 at
// the base's 1188 bytes: r14 and r15 exchanged for the addresses of the first wait's count and timeout
// (0x134fbd6)
template void Table00205f60<AtomicRef0045c470<Object016b9108>, 128>::clear();
