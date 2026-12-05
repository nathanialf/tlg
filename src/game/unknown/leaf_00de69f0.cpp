/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: a script library function, the entry "tmpname" of the
 * registration table at 0x16bcda0 (name, function pairs); it raises the error
 * "unable to generate a unique filename" through FUN_00dbe320 (variadic: al
 * zeroed), as a tail call, and returns its result. The VM's strings name
 * lua_State and hks; FUN_00dbe320 is the error call (luaL_error, tlg_hks.h). The
 * C function's own name is unknown. */
int FUN_00de69f0(lua_State *state) /* derived name */
{
    return FUN_00dbe320(state, "unable to generate a unique filename");
}
