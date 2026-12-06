/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_game_name.h"

/* derived names: the object at +0x38 of the record at +0x108 of the object
 * the pointer at 0x57c9390 holds: its table of breakable records
 * (leaf_00a18070.cpp), as leaf_001b3e80.cpp reaches it */
struct Object00a18070;

struct Member057c9390_108 { /* derived name */
    u8 unknown0[0x38];
    Object00a18070 *unknown38; /* +0x38 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Member057c9390_108 *unknown108;
};

extern Object057c9390 *D_57c9390;

int FUN_00a184a0(Object00a18070 *self, const Name &value, const Name &status); /* derived name */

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
        found = FUN_00a184a0(D_57c9390->unknown108->unknown38, value, status);
    }
    pushBoolean(state, found);
    return 1;
}
