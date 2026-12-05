/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: the package library's preload loader (Lua's
 * loader_preload): the module named by the first argument from
 * package.preload; nothing when it holds none, else the loader, which must
 * be a function */
// NONMATCHING: 183/185, one compare: the first hksi_lua_remove's frame test is `cmp edx, 1; jle` in
// the base (the second's `cmp eax, 2; jl`, as both are here; the IR's compare is `slt 2` for both).
int FUN_00ddcf80(lua_State *s)
{
    const char *name = hksi_luaL_checklstring(s, 1, 0);
    hksi_lua_getfield(s, LUA_GLOBALSINDEX, "package");
    if (!isTable(s, -1))
        FUN_00dbe320(s, "global 'package' should be a table");
    hksi_lua_getfield(s, -1, "preload");
    if (!isTable(s, -1))
        FUN_00dbe320(s, "'package.preload' must be a table");
    hksi_lua_getfield(s, -1, name);
    if (typeAt(s, -1) == 0) {
        pop(s, 3);
        return 0;
    }
    hksi_lua_remove(s, -2);
    hksi_lua_remove(s, -2);
    const int type = typeAt(s, -1);
    if (!(type == 9 || type == 10))
        FUN_00dd3450(s, 1, "preloader expects a function");
    return 1;
}
