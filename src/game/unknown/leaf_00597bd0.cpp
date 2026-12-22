/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_counted00597bd0.h"
#include "tlg_game_node.h"

/* derived names: FUN_00597bd0 appends a reference to an array of references
 * to Counted00597bd0: tlg_game_array.h's push, instantiated here (the growth
 * is the header's); the body is FUN_001b59d0's byte for byte. Called from 4
 * sites in 2 functions (FUN_00742080, FUN_0083c400), which see the body. */
template void
Array05943280<Ref00503fb0<Counted00597bd0>>::push(const Ref00503fb0<Counted00597bd0> &);
