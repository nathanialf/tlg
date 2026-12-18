/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b1c18.h"
#include "tlg_game_object016b9108.h"

#include "tlg_hks.h"

/* derived names: the script C function "LoadOldData" (FUN_001bd010, lea at
 * 0x1db4fa): passes the state and what FUN_00a267c0 returns for the record at
 * +0x108 of the object the pointer at 0x57c9390 holds to FUN_00c89360, and
 * returns one result. */
struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108;
};

extern Object057c9390 *D_57c9390;

/* leaf_00a267c0.cpp: the old data loaded from the record */
Object016b9108 *FUN_00a267c0(Object016b1c18 *record); /* derived name */

int FUN_001b2fb0(lua_State *state) /* derived name */
{
    FUN_00c89360(state, FUN_00a267c0(D_57c9390->unknown108));
    return 1;
}
