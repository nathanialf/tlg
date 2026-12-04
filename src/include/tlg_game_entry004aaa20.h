/* src/include/tlg_game_entry004aaa20.h: the entries of the array at +0x68
 * of Object016a9f90 (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_ENTRY004AAA20_H
#define TLG_GAME_ENTRY004AAA20_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"

/* derived names: a Name and an int, 8 bytes aligned 4; their array's
 * clear() is FUN_004aaa20 (leaf_004aaa20.cpp), called by Object016a9f90's
 * destructor (FUN_004aa510) */
struct Entry004aaa20 { /* derived name */
    Name name;         /* +0x0 */
    int unknown4;      /* +0x4 */
};

#endif
