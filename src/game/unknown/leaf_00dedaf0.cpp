/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: a script C function that takes one value (luaL_checkany),
 * drops it and pushes whether its type is 5 or 12; one result */
/* the answer pushed in two arms: the base tests 12 and 5 as one switch (`cmp ecx, 0xc; je;
 * cmp ecx, 5; jne` at 0xdedb4b) with the boolean's 1 or 0 stored in each arm, and keeps the
 * pop's store of the top (0xdedb36) apart from the push's in the join */
int FUN_00dedaf0(lua_State *state) /* derived name */
{
    luaL_checkany(state, 1);
    int type = typeOf(state, 1);
    --state->top;
    if (type == 5 || type == 12)
        pushBoolean(state, true);
    else
        pushBoolean(state, false);
    return 1;
}
