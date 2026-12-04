/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_kindcollect.h"

/* derived names (tlg_game_kindcollect.h): FUN_00351820 appends a
 * reference to the array (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Called from 2 sites in 1 function (FUN_0134cf50). */
void FUN_00351820(Array05943280<Ref00503fb0<Object016a87b8>> *array,
                  const Ref00503fb0<Object016a87b8> &value) /* derived name */
{
    array->push(value);
}
