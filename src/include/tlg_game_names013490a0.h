/* src/include/tlg_game_names013490a0.h: a record of nine names (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_NAMES013490A0_H
#define TLG_GAME_NAMES013490A0_H

#include "tlg_game_name.h"

/* derived names: a record of nine names from +0xc (FUN_00295010 and
 * FUN_01349f20 destroy it; Object016c72b8 holds an array of them); the
 * first 12 bytes are not traced. Its destructor is FUN_013490a0
 * (leaf_013490a0.cpp). */
struct Names013490a0 { /* derived name */
    ~Names013490a0();

    u8 unknown0[0xc];
    Name namec;  /* +0xc */
    Name name10; /* +0x10 */
    Name name14; /* +0x14 */
    Name name18; /* +0x18 */
    Name name1c; /* +0x1c */
    Name name20; /* +0x20 */
    Name name24; /* +0x24 */
    Name name28; /* +0x28 */
    Name name2c; /* +0x2c */
};

#endif
