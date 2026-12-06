/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted002a8510.h"

/* derived names: FUN_002a8510 appends a reference to the array
 * (tlg_game_array.h's push; the growth is the header's); the body is
 * FUN_001b59d0's byte for byte. Called from 3 sites in 3 functions
 * (FUN_002f9ed0, FUN_0031db80, FUN_00338370). A caller forms the array's
 * address at +0x628 of its object. */
void FUN_002a8510(Array05943280<Ref00503fb0<Counted002a8510>> *array,
                  const Ref00503fb0<Counted002a8510> &value) /* derived name */
{
    array->push(value);
}
