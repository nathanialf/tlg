/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* Lua's luaB_pairs by its body (derived name): for a table or structure
 * argument, the iterator in the running function's first upvalue, the
 * argument and nil; three results. */
int FUN_00ddcbf0(lua_State *s) /* derived name */
{
    hksL_checktable(s, 1);
    hksi_lua_pushvalue(s, LUA_GLOBALSINDEX - 1);
    hksi_lua_pushvalue(s, 1);
    pushNil(s);
    return 3;
}
