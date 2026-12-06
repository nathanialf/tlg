/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: FUN_00a837b0 empties an array of counted references to
 * Object016b9108 and gives its block back (tlg_game_array.h's clear), out of
 * line: the array's own member, instantiated here until a caller of it is
 * written. Object016b2468's destructor (0xa7e620) calls it on the arrays it
 * then destroys with 0x134f620, that element class's destructor. */
template void Array05943280<Ref00503fb0<Object016b9108>>::clear();
