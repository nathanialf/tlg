/* src/include/tlg_game_member00e57ec0.h: the member at +0x310 of
 * Object016bd958 (leaf_00e57ec0.cpp; game region, docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_MEMBER00E57EC0_H
#define TLG_GAME_MEMBER00E57EC0_H

#include "tlg_types.h"

/* derived name: 0x10 bytes never stored by Object016bd958's constructor
 * (FUN_00e57ec0); its default constructor is defined apart from its users
 * (member00e57ec0.cpp) and is empty. Its trace in FUN_00e57ec0: the zero
 * of +0x300 (`vmovups` at 0xe57f72) is stored before the zeros of +0x320
 * (0xe57f7a) and +0x330 (0xe57f85), where a call to this constructor ended
 * MemCpyOpt's scan at the unit stage; the link inlines the empty body,
 * which leaves no bytes. */
struct Member00e57ec0 { /* derived name */
    Member00e57ec0();

    u8 unknown0[0x10];
};

#endif
