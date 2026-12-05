/* src/include/tlg_game_slots0136efa0.h: a set of three named slots (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_SLOTS0136EFA0_H
#define TLG_GAME_SLOTS0136EFA0_H

#include "tlg_types.h"
#include "tlg_game_name.h"

/* derived names: three slots of 0x28 bytes, each 32 bytes of data and two
 * names, then 0x18 bytes (FUN_0136f080 makes the names empty, clears the set
 * and releases each slot's first name; FUN_007f1630, FUN_007f4cd0 and
 * FUN_007f9b40 clear it; FUN_007f41d0 and FUN_007f48c0 destroy the one at
 * +0x90 and +0xa0 of their objects). The data's meaning is not traced. */
struct Slot0136efa0 { /* derived name */
    u8 unknown0[0x20];
    Name name20; /* +0x20 */
    Name name24; /* +0x24 */
};

struct Slots0136efa0 { /* derived name */
    Slots0136efa0();
    ~Slots0136efa0();

    void clear();

    Slot0136efa0 slots[3]; /* +0x0 */
    u32 unknown78[4];      /* +0x78 */
    u64 unknown88;         /* +0x88 */
};

#endif
