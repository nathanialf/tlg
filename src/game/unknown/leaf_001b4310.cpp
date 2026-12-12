/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b1c18.h"

/* derived names: the object the pointer at 0x57c9390 holds: the save
 * record at +0x108, whose game progress holds the breakable records
 * (leaf_00a18070.cpp) */
struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

/* derived name: a script C function, the question of SetBreakableStatus
 * (FUN_001b41c0): with exactly two arguments, whether the table at +0x38
 * of the record at +0x108 of the object the pointer at 0x57c9390 holds has
 * a record of the first string's Name with the second's among its
 * statuses (FUN_00a184a0); false otherwise; one result. */
int FUN_001b4310(lua_State *state) /* derived name */
{
    int found = 0;
    if (argumentCount(state) == 2) {
        Name value = nameArgument(state, 1);
        Name status = nameArgument(state, 2);
        found = D_57c9390->unknown108->GameProgress.get()->FUN_00a184a0(value, status);
    }
    pushBoolean(state, found);
    return 1;
}
