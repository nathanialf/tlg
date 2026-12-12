/* src/include/tlg_game_entry01388db0.h: the entries of the tables of 32
 * buckets FUN_01388db0 empties (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_ENTRY01388DB0_H
#define TLG_GAME_ENTRY01388DB0_H

#include "tlg_game_name.h"
#include "tlg_game_nametable.h"

/* derived names: an entry of the inner tables of 32 buckets, 0x18 bytes:
 * the hash, the name, the name's value (a float: FUN_00a162b0 adds to it,
 * `vaddss xmm1, xmm0, xmm2` stored at 0xa1666b), the next */
struct InnerEntry01388db0 { /* derived name */
    u32 hash;               /* +0x0 */
    Name name;              /* +0x4 */
    float value;            /* +0x8 */
    u8 unknownc[0x4];
    InnerEntry01388db0 *next; /* +0x10 */
};

/* derived names: an entry of a table of 32 buckets emptied by
 * FUN_00a17930, FUN_00a17bb0, FUN_01356520 and three more: the hash, the name, a table of its own it deletes
 * (its destructor inlined, then operator delete), the next. The table is
 * deleted before the name is released. */
struct Entry01388db0 { /* derived name */

    ~Entry01388db0()
    {
        delete table;
    }

    u32 hash;                                 /* +0x0 */
    Name name;                                /* +0x4 */
    NameTable<InnerEntry01388db0, 32> *table; /* +0x8 */
    Entry01388db0 *next;                      /* +0x10 */
};

/* the emptying of a table of these entries is compiled once, in its own
 * unit (leaf_01388db0.cpp, FUN_01388db0), and called by every user: the
 * base calls it from FUN_00a17930 (0xa17af0), FUN_00a17bb0 (0xa17ed7) and
 * the destructor of the condor's state (FUN_01389ca0); in line it would
 * cost under the unit stage's limit (205 to 209 against 225, measured) */
extern template void NameTable<Entry01388db0, 32>::clear();

#endif
