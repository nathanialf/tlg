/* src/include/tlg_game_counted00c23a40.h: the objects FUN_00c23a40 appends
 * a reference to (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_COUNTED00C23A40_H
#define TLG_GAME_COUNTED00C23A40_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: an object counted by the references an array holds (the
 * count at +0x8, tlg_game_node.h's Ref00503fb0); FUN_00c23a40
 * (leaf_00c23a40.cpp) appends a reference to the array, called from 2 sites
 * in 1 function (FUN_00d2fff0) */
struct Counted00c23a40 : Counted00c14bc0 { /* derived name */
};

void FUN_00c23a40(Array05943280<Ref00503fb0<Counted00c23a40>> *array,
                  const Ref00503fb0<Counted00c23a40> &value);

#endif
