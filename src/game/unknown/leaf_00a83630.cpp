/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00a83630.h"

/* derived names: FUN_00a83630 appends a reference (tlg_game_counted00a83630.h) to the array (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Called from 14 sites in 5 functions (FUN_00a7c0c0, FUN_00a7cc90, FUN_00a7d7e0, FUN_00a7eaa0 and others). */
void FUN_00a83630(Array05943280<Ref00503fb0<Counted00a83630>> *array,
                  const Ref00503fb0<Counted00a83630> &value) /* derived name */
{
    array->push(value);
}
