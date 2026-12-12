/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hksi_lua_call (leaf_00d95e60.cpp) */
void FUN_00d95e60(lua_State *s, int nargs, int nresults);

/* The script table library's "foreachi" (Lua's foreachi; its entry in the
 * table at 0x16bd100, derived name): the function argument called with each
 * index from 1 to the table argument's length and the value there until it
 * returns a value other than nil, which is returned; no result when every
 * call returns nil. */
// NONMATCHING: module only: equal (120 instructions, 438 bytes) in the mini with hks_assert.cpp and
// leaf_00dd38c0.cpp (round 1780C); with hksObject.cpp (FUN_00db8860's draft body, called here out of line
// as the base does) the loop's tail changes (the result's 1 set in its own blocks after the loop where the
// base sets it before hksi_lua_call), 40/123, 471 bytes for 438
int FUN_00dde930(lua_State *s) /* derived name */
{
    hksi_luaL_checktype(s, 1, 5, "table");
    hksi_luaL_checktype(s, 2, 6, "function");
    setTop(s, 2);
    const int n = hksi_lua_objlen(s, 1);
    for (int i = 1; i <= n; i++) {
        hksi_lua_pushvalue(s, 2);
        pushInteger(s, i);
        hksi_lua_rawgeti(s, 1, i);
        FUN_00d95e60(s, 2, 1);
        if (typeAt(s, -1) != 0)
            return 1;
        pop(s, 1);
    }
    return 0;
}
