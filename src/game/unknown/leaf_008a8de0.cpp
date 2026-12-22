/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013bb780.h"

/* derived names: FUN_008a8de0 appends a reference to an array of images
 * (Object00d6eeb0, registered as Texture): the typed layer's push
 * (tlg_game_array01343a80.h's RefArray0134f620), instantiated here; the body
 * is FUN_001b59d0's byte for byte. Called from 12 sites in 5 functions
 * (FUN_00880c00, FUN_0088b4e0, FUN_00c32940, FUN_00d6f0f0, FUN_00d6ff00: the
 * global arrays at 0x5989e88 and 0x5989ea0 in the last two). */
template void RefArray0134f620<Object00d6eeb0>::push(const Ref00503fb0<Object016b9108> &);
