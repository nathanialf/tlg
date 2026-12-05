/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived names: luaL_error (FUN_00dbe320) and the C library's open of a
 * module from its file name on a search path (FUN_00de5470, "luaopen_%s",
 * its body not written) */
int FUN_00dbe320(lua_State *state, const char *format, ...);
void FUN_00de5470(const char *name, const char *filename, const char *path); /* derived name */

/* derived name: the package library's C loader (Lua's loader_C): the
 * module named by the first argument found on package.cpath, its dots
 * made slashes for the file's name */
// NONMATCHING: the dots' loop only (93/139): SimplifyCFG folds the end test and the dot test of the
// header's one load into a switch (dot first, then zero, the store's arm threaded back); the base's
// loop is rotated with no switch (the dot test on the phi, the next character loaded and tested after)
int FUN_00ddd800(lua_State *s)
{
    const char *name = hksi_luaL_checklstring(s, 1, 0);
    hksi_lua_getfield(s, LUA_GLOBALSINDEX, "package");
    const int type = typeAt(s, -1);
    if (type != 5 && type != 12)
        FUN_00dbe320(s, "global 'package' should be a table");
    hksi_lua_getfield(s, -1, "cpath");
    const char *path = toLString(s, -1, 0);
    if (!path)
        FUN_00dd38c0(s, -1, "string");
    pop(s, 2);
    char filename[256];
    memcpy(filename, name, strlen(name) + 1);
    for (int i = 0; filename[i]; i++) {
        if (filename[i] == '.')
            filename[i] = '/';
    }
    FUN_00de5470(name, filename, path);
    return 0;
}
