/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hksi_lua_call (leaf_00d95e60.cpp) */
void FUN_00d95e60(lua_State *s, int nargs, int nresults);

/* The script table library's "foreach" (its table at 0x16bd100, name and
 * function in turn): the function argument called with each key and value
 * of the table argument until it returns a value other than nil, which is
 * returned; no result when every call returns nil. */
int FUN_00dde760(lua_State *s) /* derived name */
{
    hksi_luaL_checktype(s, 1, 5, "table");
    hksi_luaL_checktype(s, 2, 6, "function");
    setTop(s, 2);
    pushNil(s);
    while (hksi_lua_next(s, 1)) {
        hksi_lua_pushvalue(s, 2);
        hksi_lua_pushvalue(s, -3);
        hksi_lua_pushvalue(s, -3);
        FUN_00d95e60(s, 2, 1);
        if (typeAt(s, -1) != 0)
            return 1;
        pop(s, 2);
    }
    return 0;
}
