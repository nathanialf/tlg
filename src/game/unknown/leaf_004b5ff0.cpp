/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted004b5ff0.h"

/* FUN_004b5ff0: the array of counted references to
 * tlg_game_counted004b5ff0.h's class has its append (tlg_game_array.h's
 * push; the growth is the header's) as a function of its own in the
 * executable: the member instantiated here. The body is FUN_001b59d0's byte
 * for byte. Called from 2 sites in FUN_004b5760. */
template void
Array05943280<Ref00503fb0<SoldierTargetInfo>>::push(const Ref00503fb0<SoldierTargetInfo> &);
