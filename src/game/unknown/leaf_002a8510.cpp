/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"

/* FUN_002a8510: the array of counted references to the paths
 * (tlg_game_object016ab1d8.h) has its append (tlg_game_array.h's push; the
 * growth is the header's) as a function of its own in the executable: the
 * member instantiated here. The body is FUN_001b59d0's byte for byte.
 * Called from 3 sites in 3 functions (FUN_002f9ed0, FUN_0031db80,
 * FUN_00338370); a caller forms the array's address at +0x628 (the condor's
 * paths, tlg_game_condor0031e070.h) or +0x670 of its object. */
template void Array05943280<Ref00503fb0<Object016ab1d8>>::push(const Ref00503fb0<Object016ab1d8> &);
