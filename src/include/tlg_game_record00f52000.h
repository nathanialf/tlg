/* src/include/tlg_game_record00f52000.h: the element of the arrays
 * FUN_00f52000 appends to (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_RECORD00F52000_H
#define TLG_GAME_RECORD00F52000_H

#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived names: the 32-byte element of an array appended to by
 * FUN_00f3c260, FUN_00faf970, FUN_00ffe820 and seven more: an int, then a 16-byte
 * aligned rotation copied lane by lane, kept under the name whose index the
 * int is (FUN_00fb1990; FUN_00f51f20 and FUN_00f52000 are the same bytes,
 * each over its own element) */
struct Record00f52000 { /* derived name */
    int unknown0;       /* +0x0 */
    Float4A unknown10;  /* +0x10 */
};

/* the append, compiled once in leaf_00f52000.cpp (the row FUN_00f52000) */
extern template void Array05943280<Record00f52000>::push(const Record00f52000 &);

#endif
