/* src/include/tlg_game_counted002a8510.h: the counted objects an owner keeps
 * in an array of references (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_COUNTED002A8510_H
#define TLG_GAME_COUNTED002A8510_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_types.h"

/* derived names: an object counted by the references an array holds (the
 * count at +0x8, tlg_game_node.h's Ref00503fb0); the object it is attached
 * to at +0x38 (FUN_00338370 compares it before FUN_00c55dd0 attaches it).
 * The rest is not traced. */
struct Counted002a8510 : Counted00c14bc0 { /* derived name */
    u8 unknown10[0x28];
    void *owner38; /* +0x38 */
};

/* appends a reference to the array (leaf_002a8510.cpp) */
void FUN_002a8510(Array05943280<Ref00503fb0<Counted002a8510>> *array,
                  const Ref00503fb0<Counted002a8510> &value); /* derived name */

#endif
