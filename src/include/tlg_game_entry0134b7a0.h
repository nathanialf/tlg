/* src/include/tlg_game_entry0134b7a0.h: an entry of the tables of 512
 * buckets that FUN_0134b7a0 empties (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_ENTRY0134B7A0_H
#define TLG_GAME_ENTRY0134B7A0_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"

/* derived names: what an entry of FUN_0134b7a0's table owns: 8 bytes not
 * traced and two arrays of values with no destructor, given back last
 * first; the element types are not traced */
struct Lists0134b7a0 { /* derived name */
    u8 unknown0[0x8];
    Array05943280<u32> values8;  /* +0x8 */
    Array05943280<u32> values20; /* +0x20 */
};

/* derived names: an entry of a table of 512 buckets (FUN_002fed80,
 * FUN_005a74c0, FUN_00be79b0 and FUN_00be81e0 empty one): the hash, the
 * name, the lists it deletes, the next. The lists are deleted before the
 * name is released. */
struct Entry0134b7a0 { /* derived name */

    ~Entry0134b7a0()
    {
        delete lists;
    }

    u32 hash;             /* +0x0 */
    Name name;            /* +0x4 */
    Lists0134b7a0 *lists; /* +0x8 */
    Entry0134b7a0 *next;  /* +0x10 */
};

/* the table's clear() is compiled once, in leaf_0134b7a0.cpp (FUN_0134b7a0),
 * and called by its holders' destructors */
extern template void NameTable<Entry0134b7a0, 512>::clear();

#endif
