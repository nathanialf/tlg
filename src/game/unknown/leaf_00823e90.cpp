/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aea40.h"

/* derived names: FUN_00823e90 appends a reference to a graph's node to its
 * array of them, PathNode of Object016c7948 (tlg_game_array.h's push; the
 * growth is the header's); the body is FUN_001b59d0's byte for byte. Called
 * from 3 sites in 2 functions (FUN_008230d0, FUN_008271e0). */
template void Array05943280<Ref00503fb0<Object016aea40>>::push(const Ref00503fb0<Object016aea40> &);
