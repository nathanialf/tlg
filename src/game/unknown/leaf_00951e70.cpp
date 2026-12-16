/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016c79e0.h"

/* the append to the particle entities' registry (FUN_00951e70: called from
 * 2 sites in 1 function, the entity's constructor inlined into FUN_00924230):
 * the growable array's push() (tlg_game_array.h) over the references to that
 * class, out of line, the reference's raise inline; the body is FUN_001b59d0's
 * byte for byte */
template void Array05943280<Ref00503fb0<Object016c79e0>>::push(const Ref00503fb0<Object016c79e0> &);
