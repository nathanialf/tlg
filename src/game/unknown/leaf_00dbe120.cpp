/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: Lua's luaL_loadfile with the compiler's settings
 * (FUN_00dd48d0, nonzero on failure), the error raised with a status
 * (FUN_00db3c80) and lua_call (FUN_00d95e60) */
int FUN_00dd48d0(lua_State *state, HksGlobal::HksCompilerSettings *settings, const char *name);
void FUN_00db3c80(lua_State *state, int code);
void FUN_00d95e60(lua_State *s, int nargs, int nresults);

/* derived name: the base library's dofile (Lua's luaB_dofile): the file
 * named by the first argument (standard input without one) loaded and run,
 * its results returned; the frame emptied first, so all of them are the
 * call's results */
int FUN_00dbe120(lua_State *s)
{
    const char *name = 0;
    if (argumentCount(s) > 0) {
        name = hksi_luaL_checklstring(s, 1, 0);
        setTop(s, 0);
    }
    if (FUN_00dd48d0(s, &s->global->compilerSettings, name))
        FUN_00db3c80(s, -100);
    FUN_00d95e60(s, 0, -1);
    return argumentCount(s);
}
