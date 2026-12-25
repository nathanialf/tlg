/* src/include/tlg_game_object013544e0.h: the holder of three arrays that
 * FUN_013544e0 empties and FUN_013cdc40 fills (game region;
 * docs/TARGETS.md), moved from leaf_013544e0.cpp. Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT013544E0_H
#define TLG_GAME_OBJECT013544E0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_hits013685a0.h"
#include "tlg_game_object00c20c00.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived name: a set of hits emptied: FUN_01354250 takes the three arrays' locks, each count is
 * cleared, the locks are given back, the vector at +0x40 is zeroed and the pointer at +0x50 cleared */
void FUN_013544e0(Hits013685a0 *self); /* derived name */

/* derived names: the references of the array gathered about a point within a radius (not traced) */
void FUN_0075de10(Array01343a80<Ref00503fb0<Object016b9108>> *references, const Float4A *point,
                  float radius); /* derived name */

#endif
