/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the "read" entry of the "FILE*" handle's binding table at
 * 0x16bca40 (Lua's f_read by its use): the file at argument 1 read */
int FUN_00de9260(lua_State *state);

/* derived name: Lua's io_read: a file as the first argument refused; the
 * default input file (slot 1 of the library's environment) inserted as
 * argument 1 and read */
int FUN_00de7e90(lua_State *s)
{
    if (argumentCount(s) > 0 && isUserdata(s, 1))
        return FUN_00dbe320(s, "wrong #1 argument (\"*l\", \"*a\", \"*n\", number");
    hksi_lua_rawgeti(s, LUA_ENVIRONINDEX, 1);
    hksi_lua_insert(s, 1);
    return FUN_00de9260(s);
}
