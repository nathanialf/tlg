/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's auxresume by its arguments: a coroutine resumed with
 * `narg` values from the stack's top; the count of its results, or -1 with
 * the error message pushed (FUN_00ded540, its body not written) */
int FUN_00ded540(lua_State *state, lua_State *co, int narg);

/* derived name: Lua's luaB_coresume, the coroutine library's "resume" (its
 * entry in the table at 0x16bc830): the thread at argument 1 resumed with
 * the other arguments; true and its results, or false and the message */
int FUN_00decd20(lua_State *state) /* derived name */
{
    lua_State *co = toThread(state, 1);
    if (!co)
        FUN_00dd3450(state, 1, "a thread expected");
    const int r = FUN_00ded540(state, co, argumentCount(state) - 1);
    if (r < 0) {
        pushBoolean(state, false);
        hksi_lua_insert(state, -2);
        return 2;
    }
    pushBoolean(state, true);
    hksi_lua_insert(state, -(r + 1));
    return r + 1;
}
