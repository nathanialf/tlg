/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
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
// NONMATCHING: single-unit, registers and the Names' indexes: the base keeps both indexes in
// registers across the two callees (r14, ebx) and tests them 32-bit before the releases, the
// build reads them back from their slots; FUN_001b3e80's class (the callees' attributes from
// the module: FUN_00a1c420 and FUN_00a18640 are pushfq drafts; in a mini with their units and
// FUN_00a18f00's, round 1765E: 418 bytes for 406, 30/115). Round 1264D: one
// nameArgument per Name (FUN_001b3e80's form) gives 396 bytes, 34/113; the shared string 405, 46/113
int FUN_001b3ac0(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 3) {
        bool toMap = toBoolean(state, 1);
        HashedString string;
        FUN_00e81bd0(&string, state, 2);
        Name key(string);
        FUN_00e81bd0(&string, state, 3);
        Name value(string);
        if (toMap)
            D_57c9390->unknown108->PerpetualData.get()->FUN_00a1c420(key, value);
        else
            D_57c9390->unknown108->GameProgress.get()->FUN_00a18640(key, value);
    }
    return 0;
}
