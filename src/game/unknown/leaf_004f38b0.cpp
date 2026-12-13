/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aac80.h"

/* derived names: FUN_004f38b0 appends a reference to an array of references
 * to Object016aac80 (tlg_game_array.h's push; the growth is the header's);
 * the body is FUN_001b59d0's byte for byte. Called from 5 sites in 3
 * functions (FUN_004ef690, FUN_004f52d0, FUN_00506cb0: Object016aac80's slot 8
 * appends the object itself, the array at +0x98 of the object at +0xc8 of the
 * one at 0x57c9390). */
void FUN_004f38b0(Array05943280<Ref00503fb0<Object016aac80>> *array,
                  const Ref00503fb0<Object016aac80> &value) /* derived name */
{
    array->push(value);
}
