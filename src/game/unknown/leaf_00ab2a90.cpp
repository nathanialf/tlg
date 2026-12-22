/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_node.h"

/* derived name: FUN_00ab2a90 appends an interest object's reference to the
 * array at +0xa0 of the links (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Called from 2 sites
 * in 2 functions (FUN_00aa55a0, FUN_00aaba60: under the array's lock). */
void FUN_00ab2a90(Array05943280<Ref00503fb0<Object00aabe40>> *array,
                  const Ref00503fb0<Object00aabe40> &value) /* derived name */
{
    array->push(value);
}
