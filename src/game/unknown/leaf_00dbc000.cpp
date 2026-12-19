/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* Lua's luaB_next by its body (derived name), registered by FUN_00dbe830 as
 * pairs' helper and called by next (FUN_00deda10): the key and the value after
 * the key it is given in its table argument, two nils at the end; two
 * results. Written so FUN_00dbe830's address of it is defined. */
int FUN_00dbc000(lua_State *s) /* derived name */
{
    hksL_checktable(s, 1);
    setTop(s, 2);
    if (hksi_lua_next(s, 1))
        return 2;
    pushNil(s);
    pushNil(s);
    return 2;
}
