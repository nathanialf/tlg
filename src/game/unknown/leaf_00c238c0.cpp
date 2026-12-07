/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00c20c00.h"

/* derived names: FUN_00c238c0 appends a
 * reference to the array (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Called from 2 sites in 1 function (FUN_00c20c00). */
void FUN_00c238c0(Array05943280<Ref00503fb0<Counted00c238c0>> *array,
                  const Ref00503fb0<Counted00c238c0> &value) /* derived name */
{
    array->push(value);
}
