/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived name: an argument's integer (FUN_00dbf960, its body not
 * written; leaf_00dbf3f0.cpp's) */
int FUN_00dbf960(lua_State *s, int argument);

/* derived name: Lua's lua_setupvalue: a function's upvalue n set from the
 * value on the stack's top, which is popped; its name, null without one
 * (FUN_00db5d80, its body not written) */
const char *FUN_00db5d80(lua_State *s, int funcindex, int n);

/* derived name: Lua's db_setupvalue with auxupvalue for a set, the debug
 * library's "setupvalue" (its entry in the table at 0x16bc950): a script
 * function's upvalue n set to argument 3 and its name returned (nil
 * without one); nothing for a C function */
int FUN_00deba50(lua_State *state) /* derived name */
{
    hksi_luaL_checktype(state, 1, 6, "function");
    const int n = FUN_00dbf960(state, 2);
    luaL_checkany(state, 3);
    setTop(state, 3);
    const HksObject *function = state->base;
    if (function < state->top && (function->type & 0xf) == 10)
        return 0;
    pushString(state, FUN_00db5d80(state, 1, n));
    return 1;
}
