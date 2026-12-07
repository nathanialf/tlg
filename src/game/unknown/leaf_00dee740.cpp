/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hksi_lua_pcall (the name from its assertion message): the function
 * below nargs arguments called in protected mode, 0 for a success
 * (FUN_00d95600, its body not written) */
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* derived name: Lua's luaB_xpcall, the base library's "xpcall" (its entry
 * in the table at 0x16bc740): the first argument called in protected mode
 * with the second as its error handler; whether it succeeded, then its
 * results or the handler's */
// NONMATCHING: setTop's end only (FUN_00deb930's residual): the base stores the top in both arms
// before the reload of the base, here once after it; 422 bytes as the base, the rest equal
int FUN_00dee740(lua_State *state) /* derived name */
{
    luaL_checkany(state, 2);
    setTop(state, 2);
    hksi_lua_insert(state, 1);
    const int status = FUN_00d95600(state, 0, -1, 1);
    pushBoolean(state, status == 0);
    hksi_lua_replace(state, 1);
    return argumentCount(state);
}
