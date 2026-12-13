/* src/include/tlg_game_array058339c0.h: the array of references at
 * 0x58339c0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ARRAY058339C0_H
#define TLG_GAME_ARRAY058339C0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108_inline.h"

/* derived name: the objects of Object016cffe8 put in by its slot 7 under the
 * array's lock (0x139b817 to 0x139b9c4); built by FUN_00b46260
 * (func_00b46260.cpp), read by FUN_00a092d0, FUN_00b45f80 and slot 8 */
extern Array01343a80<Ref00503fb0<Object016cffe8>> D_58339c0;

/* appends a reference to the array (leaf_00b46580.cpp) */
void FUN_00b46580(const Ref00503fb0<Object016cffe8> &value); /* derived name */

#endif
