/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4ce0.h"

/* FUN_00b16e40: tlg_game_array.h's push over the guide's references, the
 * instance itself (the count raised, the block grown when it is full, then
 * the reference's copy); its body is FUN_001b59d0's byte for byte. Called
 * from 7 sites in 4 functions (FUN_00b13320, FUN_00b14040, FUN_013904c0,
 * FUN_013907f0); FUN_013ab5f0 inlines it. */
template void Array05943280<Ref00503fb0<Object016b9108>>::push(const Ref00503fb0<Object016b9108> &);
