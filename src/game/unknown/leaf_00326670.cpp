/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_value00326670.h"

/* derived names: FUN_00326670 empties an array of counted references and
 * gives its block back (tlg_game_array.h's clear), out of line: the array's
 * own member, instantiated here (its caller FUN_00326200 calls it,
 * leaf_00326200.cpp). The referenced class is not traced. */
template void Array05943280<Ref00503fb0<Value00326670>>::clear();
