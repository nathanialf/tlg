/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b1c18.h"

/* derived names: a script function registered by FUN_00a27090 under the
 * script name "Treasure_Lua_DbgReset" with no usage string as a Havok Script
 * C function (the VM's strings name lua_State): empties the perpetual
 * data's four arrays of treasure names ("treasures", "equipTreasures",
 * "useTreasures" and "onceEquipTreasures", 0x18 bytes each from +0x38 of the
 * record at +0x30 of the save record, +0x108 of the object the pointer at
 * 0x57c9390 holds), each through the array's clear(0) (FUN_01344d90), and
 * returns 0 (no results). The C function's own name is unknown. */
struct lua_State;

struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

int FUN_00a27850(lua_State *) /* derived name */
{
    Object016ce308 *data = D_57c9390->unknown108->PerpetualData.get();
    data->treasures.clear(0);
    data->equipTreasures.clear(0);
    data->useTreasures.clear(0);
    data->onceEquipTreasures.clear(0);
    return 0;
}
