/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_game_name.h"

/* derived names: the two objects at +0x30 and +0x38 of the record at
 * +0x108 of the object the pointer at 0x57c9390 holds: the map of names
 * under a lock (leaf_00a1c420.cpp) and the table of values by id
 * (leaf_00a18070.cpp) */
struct Object00a1c420;
struct Object00a18070;

struct Member057c9390_108 { /* derived name */
    u8 unknown0[0x30];
    Object00a1c420 *unknown30; /* +0x30 */
    Object00a18070 *unknown38; /* +0x38 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Member057c9390_108 *unknown108;
};

extern Object057c9390 *D_57c9390;

void FUN_00a1c420(Object00a1c420 *self, const Name &key, const Name &value); /* derived name */
void FUN_00a18640(Object00a18070 *self, const Name &key, const Name &value); /* derived name */

/* derived name: a script C function: with exactly three arguments, the
 * first's truth picks where the Names the second and third strings make
 * go: to the map at +0x30 (FUN_00a1c420) when true, to the table at +0x38
 * (FUN_00a18640) when false; returns 0 (no results) */
// NONMATCHING: single-unit, registers and the Names' indexes: the base keeps both indexes in
// registers across the two callees (r14, ebx) and tests them 32-bit before the releases, the
// build reads them back from their slots; FUN_001b3e80's class (the callees' attributes from
// the module: FUN_00a1c420 is a pushfq draft, FUN_00a18640 not written). Round 1264D: one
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
            FUN_00a1c420(D_57c9390->unknown108->unknown30, key, value);
        else
            FUN_00a18640(D_57c9390->unknown108->unknown38, key, value);
    }
    return 0;
}
