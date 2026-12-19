/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the body of the string library's upper and lower (Lua's
 * str_upper and str_lower, FUN_00de1630 and FUN_00de1650, which pass the
 * character's conversion FUN_00de3000 or FUN_00de2e60): the first
 * argument's characters, each converted, pushed as one string */
void FUN_00de2e90(lua_State *s, int (*convert)(int))
{
    size_t length = 0;
    const char *string = hksi_luaL_checklstring(s, 1, &length);
    luaL_Buffer b;
    hksi_luaL_buffinit(s, &b);
    for (size_t i = 0; i < length; i++)
        luaL_addchar(&b, convert(string[i]));
    luaL_pushresult(&b);
}
