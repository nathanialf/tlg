/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b1c18.h"

/* derived names: the object the pointer at 0x57c9390 holds: the save
 * record at +0x108 (tlg_game_object016b1c18.h), whose two records hold a
 * table of names by name each: PerpetualData's (leaf_00a1c420.cpp) and
 * GameProgress's (tlg_game_object016ce240.h) */
struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

/* derived name: a script C function: with exactly three arguments, the
 * first's truth picks where the Names the second and third strings make
 * go: to the map at +0x30 (FUN_00a1c420) when true, to the table at +0x38
 * (FUN_00a18640) when false; returns 0 (no results) */
int FUN_001b3ac0(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 3) {
        bool toMap = toBoolean(state, 1);
        Name key = nameArgument(state, 2);
        Name value = nameArgument(state, 3);
        if (toMap)
            D_57c9390->unknown108->PerpetualData.get()->FUN_00a1c420(key, value);
        else
            D_57c9390->unknown108->GameProgress.get()->FUN_00a18640(key, value);
    }
    return 0;
}
