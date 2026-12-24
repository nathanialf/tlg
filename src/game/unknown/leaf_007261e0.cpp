/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ac7c8.h"

/* derived name: FUN_007261e0 appends a reference to the array
 * (tlg_game_array.h's push; the growth is the header's); the body is
 * FUN_001b59d0's byte for byte. Called from 4 sites in 1 function
 * (FUN_007204d0). */
void FUN_007261e0(Array05943280<Ref00503fb0<Counted007261e0>> *array,
                  const Ref00503fb0<Counted007261e0> &value) /* derived name */
{
    array->push(value);
}
