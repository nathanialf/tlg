/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: luaL_checkinteger by its arguments (FUN_00dbf960) */
int FUN_00dbf960(lua_State *s, int argument);

/* derived name: Lua's ipairsaux, the step ipairs returns: the next index
 * and the table's value at it (the index replacing the second argument), or
 * nothing past the last value (the nil read is the one result) */
int FUN_00dbbf40(lua_State *s)
{
    const int i = FUN_00dbf960(s, 2) + 1;
    hksi_lua_rawgeti(s, 1, i);
    if (typeAt(s, -1) == 0)
        return 1;
    pushInteger(s, i);
    replaceTop(s, -3);
    return 2;
}
