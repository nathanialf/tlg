/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* luaL_checkinteger by its arguments (leaf_00de11d0.cpp) */
int FUN_00dbf960(lua_State *s, int argument);

/* hks_obj_setfenv (leaf_00db7c80.cpp) */
int FUN_00db7c80(lua_State *s, const HksObject *object, const HksObject *env);

/* derived name: Lua's lua_setfenv: the environment of the value at an index
 * set to the table on the stack's top, which is popped; whether it took */
static inline int setEnvironment(lua_State *state, int index)
{
    HksObject *object;
    int result = 0;
    if (!indexToHksObjectSafe(state, index, &object))
        result = FUN_00db7c80(state, object, state->top - 1);
    --state->top;
    return result;
}

/* derived name: Lua's luaB_setfenv, the "setfenv" entry of the base
 * library's table at 0x16bc7d0: the environment of the first argument set to
 * the table the second is; a number names the function that many levels up
 * the stack (0 the running thread's globals, no result then) */
int FUN_00def690(lua_State *state) /* derived name */
{
    luaL_checkany(state, 1);
    hksi_luaL_checktype(state, 2, 5, "table");
    setTop(state, 2);
    if (typeOf(state, 1) == 3) {
        if (toNumber(state, 1) == 0) {
            pushThread(state);
            hksi_lua_replace(state, -3);
            setEnvironment(state, -2);
            return 0;
        }
        const int level = FUN_00dbf960(state, 1);
        if (level < 0)
            FUN_00dd3450(state, 1, "level must be non-negative");
        lua_Debug ar;
        if (!hksi_lua_getstack(state, level, &ar))
            return FUN_00dbe320(state, "Invalid level %d", level);
        FUN_00d908f0(state, "f", &ar);
        hksi_lua_replace(state, 1);
    }
    setEnvironment(state, 1);
    return 1;
}
