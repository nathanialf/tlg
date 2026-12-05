/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* Lua's luaB_ipairs by its body (derived name): for a table or structure
 * argument, the iterator in the running function's first upvalue, the
 * argument and the number 0; three results. */
// NONMATCHING: hksi_hksL_checktable's type test, the class of FUN_00deda10: the base branches twice
// on (not 9 or 10) and 5, then (not 9 or 10) and 12; the build joins 5 and 12 in one `or`
int FUN_00ddcdc0(lua_State *s) /* derived name */
{
    hksi_hksL_checktable(s, 1);
    hksi_lua_pushvalue(s, LUA_GLOBALSINDEX - 1);
    hksi_lua_pushvalue(s, 1);
    pushInteger(s, 0);
    return 3;
}
