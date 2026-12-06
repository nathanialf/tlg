/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted057c9390.h"

/* derived names: FUN_00509d60 appends a counted reference (tlg_game_node.h's
 * Ref00503fb0) to an array (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Called from 2 sites
 * in 2 functions (FUN_005082d0, FUN_013325c0). */
void FUN_00509d60(Array05943280<Ref00503fb0<Counted00c14bc0>> *array,
                  const Ref00503fb0<Counted00c14bc0> &value) /* derived name */
{
    array->push(value);
}
