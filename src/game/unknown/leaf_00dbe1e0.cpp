/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's luaL_optlstring (FUN_00dd50c0, its body not
 * written) */
const char *FUN_00dd50c0(lua_State *state, int argument, const char *def, size_t *length);

/* derived name: the base library's "loadfile" (its entry in the table at
 * 0x16bc770): the file the first argument names compiled as a chunk; on
 * failure nil and the message; the error raised without a name */
int FUN_00dbe1e0(lua_State *state) /* derived name */
{
    const char *name = FUN_00dd50c0(state, 1, 0, 0);
    if (!name)
        return FUN_00dbe320(state, "Filename not provided to loadfile(). The Havok Script VM does "
                                   "not support getting the name from STDIN.");
    if (luaL_loadfile(state, name) == 0)
        return 1;
    pushNil(state);
    hksi_lua_insert(state, -2);
    return 2;
}
