/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived name: an argument's integer (FUN_00dbf960, its body not
 * written; leaf_00dbf3f0.cpp's) */
int FUN_00dbf960(lua_State *s, int argument);

/* derived name: Lua's lua_getupvalue: the name of a function's upvalue n,
 * its value pushed; null without one (FUN_00d96220, leaf_00d96220.cpp) */
const char *FUN_00d96220(lua_State *s, int funcindex, int n);

/* derived name: Lua's auxupvalue for a get, the debug library's
 * "getupvalue" (its entry in the table at 0x16bc930): the name and the
 * value of a script function's upvalue n; none for a C function or an
 * upvalue it does not have */
int FUN_00deb320(lua_State *state) /* derived name */
{
    hksi_luaL_checktype(state, 1, 6, "function");
    const int n = FUN_00dbf960(state, 2);
    const HksObject *function = state->base;
    if (function < state->top && (function->type & 0xf) == 10)
        return 0;
    const char *name = FUN_00d96220(state, 1, n);
    if (!name)
        return 0;
    pushString(state, name);
    hksi_lua_insert(state, -2);
    return 2;
}
