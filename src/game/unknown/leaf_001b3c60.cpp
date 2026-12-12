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

/* derived name: a script C function (its name not traced): with exactly
 * two arguments, the first's truth picks where the Name the second string
 * makes is looked up: in the map at +0x30 (FUN_00a1c590) when true, in the
 * table at +0x38 (FUN_00a18810) when false; the found Name's string is
 * pushed (nil for none), 1 result. FUN_001b3ac0 is the setter of the same
 * pair. */
// NONMATCHING: 513 bytes against 537, the slots as the base's (the found Names temporaries: no
// lifetime markers, so their own slots), registers only: the base keeps the key's index in r14
// and each found index in r15/r13 across the calls and their releases, the build reads them
// back from their slots; FUN_001b3ac0's and FUN_001b3e80's class (the callees' reference
// parameters read-only in the module): FUN_00a1c590 and FUN_00a18810 (0x192 each) not written
int FUN_001b3c60(lua_State *state) /* derived name */
{
    if (argumentCount(state) != 2)
        return 0;
    bool fromMap = toBoolean(state, 1);
    Name key = nameArgument(state, 2);
    if (fromMap)
        pushString(state, D_57c9390->unknown108->PerpetualData.get()->FUN_00a1c590(key).string());
    else
        pushString(state, D_57c9390->unknown108->GameProgress.get()->FUN_00a18810(key).string());
    return 1;
}
