/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hksi_lua_pcall (the name from its assertion message): the function
 * below nargs arguments called in protected mode, 0 for a success
 * (FUN_00d95600, its body not written) */
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* derived name: Lua's luaB_pcall, the base library's "pcall" (its entry in
 * the table at 0x16bc730): the first argument called with the others in
 * protected mode; whether it succeeded, then its results or the error */
// NONMATCHING: the insert's loop latch: the base counts the moves down to zero (`dec esi` before the loop,
// `dec esi; jne`: the exit test replaced by a count), the build tests the counter against 1
// (`cmp esi, 1; jg`); everything else equal (362 bytes for 359)
int FUN_00dee5d0(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    luaL_checkany(state, 1);
    const int status = FUN_00d95600(state, count - 1, -1, 0);
    pushBoolean(state, status == 0);
    hksi_lua_insert(state, 1);
    return argumentCount(state);
}
