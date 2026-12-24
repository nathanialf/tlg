/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0139b6b0.h"

/* derived names: FUN_01347370 empties an array of the faces a query found (tlg_game_object0139b6b0.h:
 * 96 bytes aligned on 16, a counted reference at +0x58) and makes its capacity the argument exactly
 * (tlg_game_array.h's clear(unsigned)), out of line: the array's own member, instantiated here.
 * FUN_0021e920 calls it twice (0x21eaa9, 0x21eb3e). */
template void Array05943280<Entry01347230>::clear(unsigned);
