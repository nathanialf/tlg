/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ba058.h"

/* FUN_00d1dec0 appends a reference to a RagdollExt to the array of the
 * game object's holder (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Called from 2 sites
 * in 1 function (FUN_00d1da80). */
void FUN_00d1dec0(Array05943280<Ref00503fb0<Object016ba058>> *array,
                  const Ref00503fb0<Object016ba058> &value) /* derived name */
{
    array->push(value);
}
