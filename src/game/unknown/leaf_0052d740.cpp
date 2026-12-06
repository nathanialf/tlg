/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: FUN_0052d740 empties an array of counted references to a
 * capacity of 64 (tlg_game_array.h's reset() with 64), out of line: the
 * eight calls of FUN_01354fe0 from 0x1355c70, each with an array's address
 * and nothing else. Instantiated here, where its caller's unit is not known.
 * The referenced class is not traced. */
template void Array0052d740<Ref00503fb0<Object016b9108>, 64>::reset();
