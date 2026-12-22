/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: FUN_01351240 takes the element at an index out of an array
 * of references another thread may replace, the last element put in its
 * place (tlg_game_array.h's removeSwap), out of line: the array's own
 * member, instantiated here over the node's children's reference
 * (FUN_00c57120, FUN_00c55060 and FUN_00c55dd0 call it on them). */
template int Array05943280<Ref00503fb0<Object016b9108>>::removeSwap(unsigned);
