/* src/include/tlg_game_member00e56c10.h: the member at +0x4d8 of
 * Object016bd8e8 (leaf_00e56e40.cpp; game region, docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_MEMBER00E56C10_H
#define TLG_GAME_MEMBER00E56C10_H

#include "tlg_types.h"

/* derived name: 8 bytes never stored by Object016bd8e8's constructor
 * (FUN_00e56c10) or its destructor (FUN_00e56e40); its default constructor
 * is defined apart from its users (member00e56c10.cpp) and is empty. Its
 * trace in FUN_00e56c10: the clear of +0x240 to +0x4d7 (the memset call at
 * 0xe56c58) ends at this member and comes before the zero of +0x920
 * (0xe56c61) and the names' (0xe56c7b), where a call to this constructor
 * ended MemCpyOpt's scan at the unit stage; the link inlines the empty
 * body, which leaves no bytes. */
struct Member00e56c10 { /* derived name */
    Member00e56c10();

    u8 unknown0[0x8];
};

#endif
