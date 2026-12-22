/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b87c8.h"

/* FUN_00818070: the array of counted references to lights
 * (tlg_game_object016b87c8.h) has its append (tlg_game_array01343a80.h's
 * push; the growth is the shared array's) as a function of its own in the
 * executable: the member instantiated here. The body is FUN_001b59d0's byte
 * for byte. Called from 8 sites in 6 functions (FUN_008125d0, FUN_0086bb20,
 * FUN_009520e0, FUN_00d37e50, FUN_013bc9f0, FUN_013b7160). */
template void RefArray0134f620<Object016b87c8>::push(const Ref00503fb0<Object016b87c8> &);
