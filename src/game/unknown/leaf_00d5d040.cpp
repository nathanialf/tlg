/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ba7f8.h"

/* derived name: FUN_00d5d040 appends a reference to a sound emitter's
 * array of sound parameters (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Called from 3 sites
 * in 1 function (FUN_00d5bd60, the emitter's constructor). */
void FUN_00d5d040(Array05943280<Ref00503fb0<Counted00d5d040>> *array,
                  const Ref00503fb0<Counted00d5d040> &value) /* derived name */
{
    array->push(value);
}
