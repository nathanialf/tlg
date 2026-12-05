/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the io library's close of the file on the stack's top
 * (FUN_00de9110, Lua's f_close by its use) */
int FUN_00de9110(lua_State *state);

/* derived name: Lua's io_close: with no argument, the default output file
 * (slot 2 of the library's environment) pushed, then closed */
int FUN_00de8030(lua_State *s)
{
    if (argumentCount(s) == 0)
        hksi_lua_rawgeti(s, LUA_ENVIRONINDEX, 2);
    return FUN_00de9110(s);
}
