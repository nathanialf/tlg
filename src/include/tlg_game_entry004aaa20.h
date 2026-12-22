/* src/include/tlg_game_entry004aaa20.h: the entries of the array at +0x68
 * of Object016a9f90 (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_ENTRY004AAA20_H
#define TLG_GAME_ENTRY004AAA20_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"

/* derived names: a Name and an int, 8 bytes aligned 4; their array's
 * clear() is FUN_004aaa20 (leaf_004aaa20.cpp), called by Object016a9f90's
 * destructor (FUN_004aa510) */
struct Entry004aaa20 { /* derived name */
    Name name;         /* +0x0 */
    int unknown4;      /* +0x4 */
};

/* derived names: the array of them with an emptying of its own, a function
 * the executable keeps (0x4aaa20) and calls at both of its sites (0x4aa4d0,
 * on an array just made, and 0x4aa645): not declared inline, unlike the
 * array's clear(), so its size keeps it a call (the inliner's threshold is 225
 * without the hint, 325 with it). Its lock word is stored on its own after
 * the heap index (0x4aa4c7) */
struct Entries004aaa20 : public Array01343a80<Entry004aaa20> { /* derived name */
    void clear();
};

#endif
