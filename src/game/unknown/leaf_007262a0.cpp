/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_counted007262a0.h"

/* FUN_007262a0: the array of counted references to
 * tlg_game_counted007262a0.h's class has its append (the typed layer's,
 * tlg_game_array01343a80.h's RefArray0134f620::push) as a function of its own in the
 * executable: the member instantiated here. The body is FUN_001b59d0's byte
 * for byte. Called from 4 sites in 3 functions (FUN_007204d0, FUN_0084a0a0, FUN_00858110). */
template void RefArray0134f620<Counted007262a0>::push(const Ref00503fb0<Counted007262a0> &);
