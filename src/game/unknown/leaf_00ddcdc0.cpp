/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* Lua's luaB_ipairs by its body (derived name): for a table or structure
 * argument, the iterator in the running function's first upvalue, the
 * argument and the number 0; three results. */
int FUN_00ddcdc0(lua_State *s) /* derived name */
{
    hksL_checktable(s, 1);
    hksi_lua_pushvalue(s, LUA_GLOBALSINDEX - 1);
    hksi_lua_pushvalue(s, 1);
    pushInteger(s, 0);
    return 3;
}
