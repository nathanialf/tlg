/* src/include/tlg_game_entry008e3780.h: the entries the record at +0x80 of
 * the object at 0x57c9390 keeps (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_ENTRY008E3780_H
#define TLG_GAME_ENTRY008E3780_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a 16-byte entry, an int and a counted reference to an
 * object of the root class (copied `mov ecx, [r14]; mov [rax+r15], ecx`,
 * then the reference with its count raised unless released) */
struct Entry008e3780 {
    int value;                          /* +0x0 */
    Ref00503fb0<Object016b9108> object; /* +0x8 */
};

/* derived names: the record at +0x80 of the object at 0x57c9390, as far as
 * Object016b0468's slot 7 reads it: the locked array of entries at +0x250
 * (its lock at +0x264, 0x8ee13d) */
struct Manager008e1020 { /* derived name */
    u8 unknown0[0x250];
    Array01343a80<Entry008e3780> entries250; /* +0x250 */
};

/* FUN_008e3780 (leaf_008e3780.cpp): a copy of an entry appended */
void FUN_008e3780(Array05943280<Entry008e3780> *array,
                  const Entry008e3780 &entry); /* derived name */

#endif
