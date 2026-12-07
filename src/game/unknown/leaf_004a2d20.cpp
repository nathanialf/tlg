/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object00431030.h"

/* FUN_004a2d20: the array of counted references to
 * the soldiers (tlg_game_object00431030.h) has its append (tlg_game_array.h's
 * push; the growth is the header's) as a function of its own in the
 * executable: the member instantiated here. The body is FUN_001b59d0's byte
 * for byte. Called from 2 sites in FUN_00481a70. */
template void Array05943280<Ref00503fb0<Object00431030>>::push(const Ref00503fb0<Object00431030> &);
