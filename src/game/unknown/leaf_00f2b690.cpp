/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object012ada80.h"

/* derived names: FUN_00f2b690 appends a counted reference to one of the
 * arrays of tlg_game_object012ada80.h's objects (tlg_game_array.h's push;
 * the growth is the header's); the body is FUN_001b59d0's byte for byte.
 * Called from 167 sites in 7 functions (FUN_00f27e50, FUN_01075020,
 * FUN_011f5110, FUN_0129dfe0, FUN_012adc80 and others), the arrays at +0x30,
 * +0x60 and +0x78 of the object. Instantiated here, where its callers' unit
 * is not known, as the arrays' clear is (FUN_00f2b550). The reference's
 * raise is inlined at the link (func_00c14bc0.cpp): this file alone keeps it
 * a tail call. */
template void Array05943280<Ref00503fb0<Value00f2b550>>::push(const Ref00503fb0<Value00f2b550> &);
