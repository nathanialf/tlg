/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived name: an argument's integer (FUN_00dbf960, its body not
 * written; leaf_00dbf3f0.cpp's) */
int FUN_00dbf960(lua_State *s, int argument);

/* derived name: Lua's lua_setlocal: a call's local n set from the value on
 * the stack's top, which is popped; its name, null without one
 * (leaf_00db5b50.cpp) */
const char *FUN_00db5b50(lua_State *s, const lua_Debug *ar, int n);

/* derived name: Lua's getthread (as in leaf_00deae90.cpp) */
static inline bool getThread(lua_State *state, lua_State **thread)
{
    if (hksi_lua_type(state, 1) == 8) {
        *thread = toThread(state, 1);
        return true;
    }
    *thread = state;
    return false;
}

/* derived name: Lua's db_setlocal, the debug library's "setlocal" (its
 * entry in the table at 0x16bc920): local n of the call at a level of a
 * thread set to the value after them, its name returned; nothing for a
 * negative level or a local it does not have (the value then popped) */
int FUN_00deb520(lua_State *state) /* derived name */
{
    lua_State *thread;
    const int argument = getThread(state, &thread);
    const int level = FUN_00dbf960(state, argument + 1);
    const int n = FUN_00dbf960(state, argument + 2);
    /* luaL_checkany's test without its check of the state: the function has
     * no such report (its four are at 0xdeb770 to 0xdeb835) */
    if (!(state->base + (argument + 3) - 1 < state->top))
        FUN_00dd3450(state, argument + 3, "value expected");
    if (level < 0)
        return 0;
    lua_Debug ar;
    if (!hksi_lua_getstack(thread, level, &ar))
        FUN_00dd3450(state, argument + 1, "(level out of range)");
    hksi_lua_xmove(state, thread, 1);
    const char *name = FUN_00db5b50(thread, &ar, n);
    if (!name) {
        thread->top -= 1;
        return 0;
    }
    pushString(state, name);
    return 1;
}
