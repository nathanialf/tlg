/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived names: luaL_error (FUN_00dbe320) and the C library's open of a
 * module from its file name on a search path (FUN_00de5470, "luaopen_%s",
 * its body not written) */
int FUN_00dbe320(lua_State *state, const char *format, ...);
void FUN_00de5470(const char *name, const char *filename, const char *path); /* derived name */

/* derived name: the package library's all-in-one loader (Lua's
 * loader_Croot): the library of the root of the module named by the first
 * argument (its name up to the first dot) found on package.cpath */
int FUN_00ddda10(lua_State *s)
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
    const char *dot = strchr(name, '.');
    const size_t length = dot ? dot - name : strlen(name);
    char filename[256];
    memcpy(filename, name, length);
    filename[length] = 0;
    FUN_00de5470(name, filename, path);
    return 0;
}
