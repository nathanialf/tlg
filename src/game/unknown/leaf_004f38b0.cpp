/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aac80.h"

/* derived names: FUN_004f38b0 appends a reference to an array of references
 * to Object016aac80: the typed layer's push
 * (tlg_game_array01343a80.h's RefArray0134f620), instantiated here; the body is
 * FUN_001b59d0's byte for byte. Called from 5 sites in 3 functions
 * (FUN_004ef690, FUN_004f52d0, FUN_00506cb0: Object016aac80's slot 8 appends
 * the object itself, the array at +0x98 of the object at +0xc8 of the one at
 * 0x57c9390). */
template void RefArray0134f620<Object016aac80>::push(const Ref00503fb0<Object016aac80> &);
