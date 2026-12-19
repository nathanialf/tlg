/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the base library's "rawget" (its entry in the table at
 * 0x16bc680): the table argument's value under the second argument, raw */
int FUN_00dee290(lua_State *s)
{
    hksL_checktable(s, 1);
    luaL_checkany(s, 2);
    setTop(s, 2);
    hksi_lua_rawget(s, 1);
    return 1;
}
