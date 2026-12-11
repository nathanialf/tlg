/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b1c18.h"

#include "tlg_hks.h"

struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

/* derived names: the script C function "Trophy_IsAchieveCondorEatenBarrels"
 * (FUN_001bd010 registers it through FUN_00c87e30, lea at 0x1db5ba): pushes
 * whether the barrel the first argument numbers (from 1; truncated to an
 * int) is eaten (the game progress's "condorEatenBarrels", a flag per barrel
 * at +0x88 of the record at +0x38 of the save record), false past the
 * barrels' count or with no argument; returns
 * 1 (one result). The C function's own name is unknown. */
int FUN_001b32e0(lua_State *state) /* derived name */
{
    const int index = (int)toNumber(state, 1) - 1;
    const Array01343a80<int> &barrels =
        D_57c9390->unknown108->GameProgress.get()->condorEatenBarrels;
    pushBoolean(state, barrels.size() > (unsigned)index && barrels.at(index) != 0);
    return 1;
}
