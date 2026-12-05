/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: the package library's "seeall" (Lua's ll_seeall, its entry
 * in the table at 0x16bcdf0): the module table's metatable (a new one when it
 * has none) gets the globals as its __index; no result */
int FUN_00de5850(lua_State *s)
{
    hksi_luaL_checktype(s, 1, 5, "table");
    if (!getMetatable(s, 1)) {
        FUN_00d91880(s, 0, 0);
        hksi_lua_pushvalue(s, -1);
        hksi_lua_setmetatable(s, 1);
    }
    hksi_lua_pushvalue(s, LUA_GLOBALSINDEX);
    setField(s, "__index");
    return 0;
}
