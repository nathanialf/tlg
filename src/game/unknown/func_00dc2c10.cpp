/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"

typedef int (*lua_CFunction)(lua_State *state);

/* derived names: the string library's C functions, its table's entries */
int FUN_00de0ef0(lua_State *state); /* derived name */
int FUN_00de1090(lua_State *state); /* derived name */
int FUN_00de11d0(lua_State *state); /* derived name */
int FUN_00de1400(lua_State *state); /* derived name */
int FUN_00de14d0(lua_State *state); /* derived name */
int FUN_00de1630(lua_State *state); /* derived name */
int FUN_00de1650(lua_State *state); /* derived name */
int FUN_00de1670(lua_State *state); /* derived name */
int FUN_00de17f0(lua_State *state); /* derived name */
int FUN_00de1800(lua_State *state); /* derived name */
int FUN_00de1810(lua_State *state); /* derived name */
int FUN_00de2460(lua_State *state); /* derived name */
int FUN_00dddc20(lua_State *state); /* derived name */
int FUN_00de2610(lua_State *state); /* derived name */

static const HksLibraryEntry D_16bcfa0[16] = {
#include "gen/D_16bcfa0.inc"
};

void FUN_00ddc6b0(lua_State *state, const char *name, const HksLibraryEntry *entries,
                  int count); /* derived name */

/* derived names: the VM's push of a named C function with upvalues popped
 * into it (leaf_00de9a80.cpp's declaration) */
void FUN_00dd6ba0(lua_State *state, lua_CFunction function, int upvalues, const char *name,
                  int unknown4, int unknown5);

/* derived names: opens the script library "string" (Lua's luaopen_string):
 * registers the C functions of its table under that name, sets its "format"
 * to string.format holding the compiled pattern of a format specifier as its
 * upvalue, and makes a table whose __index is the library the metatable of
 * strings; returns one result. A C function itself, in the table of library
 * openers at 0x16bd1a0 (its pointer at 0x16bd290). */
int FUN_00dc2c10(lua_State *s)
{
    FUN_00ddc6b0(s, "string", D_16bcfa0, 1);
    FUN_013aacc0(s, "format", 6);
    FUN_00dc1c70(s, "[+%-#0 ]*[%d]*[.]?[%d]*[cdEefgGiouxXsc]", 39, 0, 0);
    FUN_00dd6ba0(s, FUN_00dddc20, 1, "string.format", 1, 0);
    hksi_lua_settable(s, -3);
    /* the metatable of strings */
    FUN_013aacc0(s, "__index", 7);
    FUN_00d91880(s, 0, 1);
    hksi_lua_pushvalue(s, -2);
    hksi_lua_pushvalue(s, -4);
    hksi_lua_settable(s, -3);
    hksi_lua_setmetatable(s, -2);
    pop(s, 1);
    return 1;
}
