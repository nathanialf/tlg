/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: the package library's preload loader (Lua's
 * loader_preload): the module named by the first argument from
 * package.preload; nothing when it holds none, else the loader, which must
 * be a function */
// NONMATCHING: 183/185, one compare: the first hksi_lua_remove's frame test is `cmp edx, 1; jle` in
// the base (the second's `cmp eax, 2; jl`, as both are here; the IR's compare is `slt 2` for both).
// Round 1774D (no compile): the site shows in a mini with leaf_00db6b20.cpp, leaf_00dbe320.cpp and
// leaf_00dd38c0.cpp as well (`cmp edx, 2; jl` at +0x1dd; the mini's other differences are the
// assertion blocks' places); `cmp x, 1; jle` is what `icmp sgt x, 1` with the branch inverted
// selects to (the test's own form, `2 <= count`, before something turns it to `slt 2`): what
// keeps the first site's compare in that form in the base and not the second's is not found.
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
