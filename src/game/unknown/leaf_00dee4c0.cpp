/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: luaL_error (FUN_00dbe320) */
int FUN_00dbe320(lua_State *state, const char *format, ...);

/* derived name: the base library's select (Lua's luaB_select): for a
 * number i the arguments after the i-th (from the end for a negative i,
 * none past the last), for anything else the count of the others */
int FUN_00dee4c0(lua_State *s)
{
    const int n = argumentCount(s);
    luaL_checkany(s, 1);
    if (!isNumber(s, 1)) {
        pushInteger(s, n - 1);
        return 1;
    }
    int i = (int)toNumber(s, 1);
    if (i < 0)
        i += n;
    if (i <= 0) {
        FUN_00dbe320(s, "index out of bound");
        return n;
    }
    const int count = n - i;
    return count < 0 ? 0 : count;
}
