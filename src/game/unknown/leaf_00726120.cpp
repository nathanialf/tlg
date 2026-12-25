/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ac7c8.h"

/* derived names: a reference to a message appended to one of the character's arrays
 * (tlg_game_object016ac7c8.h; tlg_game_array.h's push, the growth the header's); the body is
 * FUN_001b59d0's byte for byte. Called from 2 sites in 1 function (FUN_0071f220). */
void FUN_00726120(Array05943280<Ref00503fb0<Object016a7620>> *array,
                  const Ref00503fb0<Object016a7620> &value) /* derived name */
{
    array->push(value);
}
