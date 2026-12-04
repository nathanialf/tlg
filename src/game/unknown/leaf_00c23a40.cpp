/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00c23a40.h"

/* derived names: (tlg_game_counted00c23a40.h) FUN_00c23a40 appends a
 * reference to the array (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Called from 2 sites in 1 function (FUN_00d2fff0). A caller forms the array's address at +0x31e78 of its object. */
void FUN_00c23a40(Array05943280<Ref00503fb0<Counted00c23a40>> *array,
                  const Ref00503fb0<Counted00c23a40> &value) /* derived name */
{
    array->push(value);
}
