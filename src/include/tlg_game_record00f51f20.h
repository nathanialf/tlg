/* src/include/tlg_game_record00f51f20.h: the element of the arrays
 * FUN_00f51f20 appends to (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_RECORD00F51F20_H
#define TLG_GAME_RECORD00F51F20_H

#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived names: the 32-byte element of an array appended to by
 * FUN_00f3bf40, FUN_00fb3150, FUN_00ffe870 and four more: an int, then a 16-byte
 * aligned point copied lane by lane; the fields are not traced
 * (FUN_00f51f20 and FUN_00f52000 are the same bytes, each over its own
 * element) */
struct Record00f51f20 { /* derived name */
    int unknown0;       /* +0x0 */
    Float4A unknown10;  /* +0x10 */
};

/* the append, compiled once in leaf_00f51f20.cpp (the row FUN_00f51f20) */
extern template void Array05943280<Record00f51f20>::push(const Record00f51f20 &);

#endif
