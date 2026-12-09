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
// NONMATCHING: 71/92, 332 bytes both (round 1693E): hksi_hksL_checktable's type test, leaf_00deda10.cpp's
// residual (90/92 under the general reader its note describes). Left beside it: setTop's
// end only, FUN_00deb930's residual (the base stores the top before it reads the base again, `mov [rbx+0x48],
// rax; mov rsi, [rbx+0x50]` at 0xdef61f; here the reload first): func_00dee290.cpp's note has the measured
// mechanism (the API function after setTop inlined by the link, here hksi_lua_setmetatable).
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
