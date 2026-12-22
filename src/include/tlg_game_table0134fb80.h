/* src/include/tlg_game_table0134fb80.h: the table of counted objects under
 * strings (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TABLE0134FB80_H
#define TLG_GAME_TABLE0134FB80_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_table00205f60.h"

/* derived name: 0x420 bytes, at +0x978 of Object016abd48, at +0x10 of
 * Object016cabc8, at +0x130 and +0x9a8 of Object016ae088. Its clear is
 * FUN_0134fb80, its remove FUN_007f3af0: FUN_007f1630 hands both that and
 * the add FUN_006162b0 the table at +0x130 (0x7f17de, 0x7f1a36), which
 * FUN_007f1290 empties (0x7f13e8) */
typedef Table00205f60<AtomicRef0045c470<Object016b9108>, 128> Table0134fb80;

static_assert(sizeof(Table0134fb80) == 0x420, "Table0134fb80 size");

#endif
