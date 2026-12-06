/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hksi_luaL_getmetafield (leaf_00d95c10.cpp) */
int FUN_00d95c10(lua_State *s, int index, const char *event);

extern const char D_15be70e[29]; /* "nil or table/struct expected" */
extern const char D_15be72b[12]; /* "__metatable" */
extern const char D_15be737[28]; /* "cannot change the metatable" */

/* derived name: Lua's luaB_setmetatable, the "setmetatable" entry of the
 * base library's table (func_00dbe830.cpp): the first argument, a table or a
 * struct, given the second (nil, a table or a struct) as its metatable,
 * refused when its metatable has a __metatable field; the first argument
 * returned */
// NONMATCHING: hksi_hksL_checktable's type test only, leaf_00deda10.cpp's residual (the base branches
// twice on (not 9 or 10) and 5, then on (not 9 or 10) and 12; the build joins 5 and 12 in one `or`);
// same size (332), the rest the base's
int FUN_00def540(lua_State *state) /* derived name */
{
    hksi_hksL_checktable(state, 1);
    const int type = typeAt(state, 2);
    if (type != 0 && type != 5 && type != 12)
        FUN_00dd3450(state, 2, D_15be70e);
    if (FUN_00d95c10(state, 1, D_15be72b))
        FUN_00dbe320(state, D_15be737);
    else {
        setTop(state, 2);
        hksi_lua_setmetatable(state, 1);
    }
    return 1;
}
