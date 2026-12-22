/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ab9d8.h"

/* derived names: FUN_005a42c0 appends a counted reference to an array unless
 * the array holds one to the same object (tlg_game_array.h's addUnique),
 * out of line: the array's own member, instantiated here for the constraints
 * of a ragdoll's parameters (called at 0x5a396d and by FUN_0135b640 at
 * 0x135c0e5). FUN_002db990 is the same body. */
template void
Array05943280<Ref00503fb0<Object016ab9d8>>::addUnique(const Ref00503fb0<Object016ab9d8> &);
