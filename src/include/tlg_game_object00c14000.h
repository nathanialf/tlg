/* src/include/tlg_game_object00c14000.h: an object of entries with a mark
 * byte each (game region; docs/TARGETS.md). derived names throughout. */
#ifndef TLG_GAME_OBJECT00C14000_H
#define TLG_GAME_OBJECT00C14000_H

#include "tlg_types.h"

/* an entry of the two tables at +0x38 and +0x40, 64 bytes (FUN_00c13b80
 * copies count of them: `shl rdx, 6`); its fields are not traced */
struct Entry00c14000 { /* derived name */
    u8 unknown0[0x40];
};

/* derived names: an object with a byte of marks per entry (the bytes at
 * +0x48, their count at +0x30) and two passes over the marked entries, each
 * run once (its done flag at +0x50 and +0x54). Called directly. Class and
 * method unknown. */
struct Object00c14000 { /* derived name */
    u8 unknown0[0x30];
    unsigned count; /* +0x30 */
    u8 unknown34[0x4];
    Entry00c14000 *entries38; /* +0x38: copied in by FUN_00c13b80 in mode 1 */
    Entry00c14000 *entries40; /* +0x40: copied in by FUN_00c13b80 in mode 2 */
    u8 *marks;                /* +0x48 */
    int first;                /* +0x50: the first pass is done */
    int second;               /* +0x54: the second pass is done */
};

/* runs the passes still to run (leaf_00c14000.cpp) */
void FUN_00c14000(Object00c14000 *object); /* derived name */

#endif
