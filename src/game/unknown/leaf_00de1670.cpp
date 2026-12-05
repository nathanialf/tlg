/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the string library's reverse (Lua's str_reverse): the
 * first argument's characters pushed in reverse order */
// NONMATCHING: the buffer's end (FUN_00de1090's residual): the base keeps the buffer's address in r13
// for the store of p and adds 0x200 to it before the loop; here the end is its own frame address
int FUN_00de1670(lua_State *s)
{
    size_t length = 0;
    const char *string = hksi_luaL_checklstring(s, 1, &length);
    luaL_Buffer b;
    hksi_luaL_buffinit(s, &b);
    for (const char *p = string + length - 1; p >= string; --p)
        luaL_addchar(&b, *p);
    luaL_pushresult(&b);
    return 1;
}
