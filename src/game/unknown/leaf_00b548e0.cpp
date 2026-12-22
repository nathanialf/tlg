/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b6860.h"

/* derived names: FUN_00b548e0 empties an array of counted references and
 * gives its block back (tlg_game_array.h's clear), out of line: the array's
 * own member, over the volumes at +0x298 of Object016b67f0 (called by its
 * slots 9 and 10 and FUN_00b527b0). */
template void Array05943280<Ref00503fb0<Object016b6860>>::clear(unsigned);
