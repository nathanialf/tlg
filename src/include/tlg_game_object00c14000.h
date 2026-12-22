/* src/include/tlg_game_object00c14000.h: an object of entries with a mark
 * byte each (game region; docs/TARGETS.md): the entries and the functions
 * over Object016b7e70 (tlg_game_object016b7e70.h). derived names throughout. */
#ifndef TLG_GAME_OBJECT00C14000_H
#define TLG_GAME_OBJECT00C14000_H

#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b7e70.h"
#include "tlg_game_transform00c14000.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived name: a block of count transforms from the heap given (the
 * thread's with none), each set to the identity */
Transforms00beee10 *FUN_00beee10(Owner05943280 *heap, int count, int flags);

/* takes the heap and the entries' parents, and makes the two tables and
 * the marks for as many entries in one block (leaf_00c13de0.cpp) */
void FUN_00c13de0(Object016b7e70 *object, Owner05943280 *heap,
                  const Array05943280<unsigned> *parents); /* derived name */

/* runs the passes still to run (leaf_00c14000.cpp) */
void FUN_00c14000(Object016b7e70 *object); /* derived name */

#endif
