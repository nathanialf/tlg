/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the base library's "rawget" (its entry in the table at
 * 0x16bc680): the table argument's value under the second argument, raw */
// NONMATCHING: hksi_hksL_checktable's test (the base's `seta`/`sete` pair form, the class of FUN_00de65e0) and
// setTop's end (the base stores the top before it reads the base again, FUN_00deb930's residual).
int FUN_00dee290(lua_State *s)
{
    hksi_hksL_checktable(s, 1);
    luaL_checkany(s, 2);
    setTop(s, 2);
    hksi_lua_rawget(s, 1);
    return 1;
}
