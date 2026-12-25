/* src/include/tlg_game_object016b3730.h: the soldier AI mode whose vtable is
 * at 0x16b3730, one of the states FUN_00abf490 builds (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3730_H
#define TLG_GAME_OBJECT016B3730_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_object00abf490.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"

/* derived names: an entry of the table at 0x582ba10 the mode looks its key
 * up in, 0x14 bytes (`add rcx, 0x14`), ended by a key of -1; the int at +0x4
 * becomes the mode's +0x24 (0xac64ad). The file's initializer (FUN_00ac7420)
 * sets twelve: two interned names at +0x8 and +0xc (FUN_013baad0's results)
 * and an int at +0x10 (-1, 0x19, 0x5c or 0); the table's destructor
 * (FUN_00ac7b90) releases +0xc, then +0x8, of each */
struct Entry0582ba10 { /* derived name */
    int key;           /* +0x0 */
    int value;         /* +0x4 */
    Name name8;        /* +0x8 */
    Name namec;        /* +0xc */
    int unknown10;     /* +0x10 */
};

/* derived names: the mode whose vtable is at 0x16b3730 (config/
 * vtables.derived.base.txt, stored by FUN_00abf490), "AIMODE_SOL_Init"
 * (slot 3, leaf_00ac7410.cpp): slot 2 is FUN_00ac6220, slot 5
 * FUN_00ac6280 (it starts), slot 7 FUN_00ac7130 (it ends). Seen here
 * through the fields its slots read; the vptr at +0x0 */
struct Mode016b3730 { /* derived name */
    u8 unknown0[0x8];
    Object00abf490 *owner; /* +0x8 */
    u8 unknown10[0x8];
    const Entry0582ba10 *entry; /* +0x18: from the table at 0x582ba10 */
    float unknown20;            /* +0x20: -1.0f when the mode starts */
    int unknown24;              /* +0x24: the entry's value */
    bool unknown28;             /* +0x28 */
};

void FUN_00ac6280(Mode016b3730 *self); /* derived name */

#endif
