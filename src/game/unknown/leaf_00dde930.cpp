/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hksi_lua_call (leaf_00d95e60.cpp) */
void FUN_00d95e60(lua_State *s, int nargs, int nresults);

/* The script table library's "foreachi" (Lua's foreachi; its entry in the
 * table at 0x16bd100, derived name): the function argument called with each
 * index from 1 to the table argument's length and the value there until it
 * returns a value other than nil, which is returned; no result when every
 * call returns nil. */
// NONMATCHING: setTop's end, FUN_00deb930's class: the base stores the top before it reads the base
// again; here the reload of the base comes first (118/120)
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
