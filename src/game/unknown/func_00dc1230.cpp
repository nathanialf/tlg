/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"

typedef int (*lua_CFunction)(lua_State *state);

/* derived names: the package library's functions: require and module (the
 * globals' table, 0x16bcdc0), loadlib and seeall (package's, 0x16bcdf0) */
int FUN_00de59e0(lua_State *state); /* derived name */
int FUN_00de5f40(lua_State *state); /* derived name */
int FUN_00de57a0(lua_State *state); /* derived name */
int FUN_00de5850(lua_State *state); /* derived name */

static const HksLibraryEntry D_16bcdc0[3] = {
#include "gen/D_16bcdc0.inc"
};

static const HksLibraryEntry D_16bcdf0[3] = {
#include "gen/D_16bcdf0.inc"
};

/* derived names: the package library's loaders (Lua's loader_preload,
 * loader_Lua, loader_C and loader_Croot) */
int FUN_00ddcf80(lua_State *state); /* derived name */
int FUN_00ddd240(lua_State *state); /* derived name */
int FUN_00ddd800(lua_State *state); /* derived name */
int FUN_00ddda10(lua_State *state); /* derived name */

void FUN_00ddc6b0(lua_State *state, const char *name, const HksLibraryEntry *entries,
                  int count); /* derived name */

/* derived names: the VM's push of a named C function with upvalues popped
 * into it (leaf_00de9a80.cpp's declaration) and Lua's luaL_findtable (its
 * body not written) */
void FUN_00dd6ba0(lua_State *state, lua_CFunction function, int upvalues, const char *name,
                  int unknown4, int unknown5);
const char *FUN_00dc1650(lua_State *state, int index, const char *name, int hashCount);

/* hks_obj_rawset (leaf_00db8af0.cpp) */
void FUN_00db8af0(lua_State *state, const HksObject *tbl, const HksObject *key,
                  const HksObject *value);

/* derived name: Lua's lua_rawset(state, -3): the table under the key and the
 * value gets the value at the key, raw; both popped */
static inline void rawSetBelow(lua_State *s)
{
    HksObject *top = s->top;
    FUN_00db8af0(s, top - 3, top - 2, top - 1);
    s->top -= 2;
}

/* derived names: the package library's loaders and the names their
 * closures carry, in the order package.loaders holds them */
struct PackageLoader {
    lua_CFunction function;
    const char *name;
};

static const PackageLoader loaders[] = {
    {FUN_00ddcf80, "preload"},
    {FUN_00ddd240, "Lua loader"},
    {FUN_00ddd800, "C loader"},
    {FUN_00ddda10, "All-in-one loader"},
};

/* derived names: opens the script library "package" (Lua's
 * luaopen_package): require and module registered in the globals, the
 * library's own functions under its name, its loaders, loaded, preload,
 * path and cpath; returns one result. A C function itself, in the table of
 * library openers at 0x16bd1a0 (its pointer at 0x16bd280). */
int FUN_00dc1230(lua_State *s)
{
    hksi_lua_pushvalue(s, LUA_GLOBALSINDEX);
    FUN_00ddc6b0(s, 0, D_16bcdc0, 1);
    pop(s, 1);
    FUN_00ddc6b0(s, "package", D_16bcdf0, 1);
    FUN_00d91880(s, sizeof loaders / sizeof loaders[0], 0);
    for (int i = 0; i < int(sizeof loaders / sizeof loaders[0]); ++i) {
        FUN_00dd6ba0(s, loaders[i].function, 0, loaders[i].name, 1, 0);
        hksi_lua_rawseti(s, -2, i + 1);
    }
    setField(s, "loaders");
    FUN_00dc1650(s, LUA_REGISTRYINDEX, "_LOADED", 2);
    setField(s, "loaded");
    pushLiteral(s, "preload", 7, 0x4f73d2f3);
    FUN_00d91880(s, 0, 1);
    rawSetBelow(s);
    pushLiteral(s, "path", 4, 0x3658f3c4);
    pushLiteral(s, "./?.lua;", 8, 0x634200d6);
    rawSetBelow(s);
    pushLiteral(s, "cpath", 5, 0xc7ffc163);
    pushLiteral(s, "./?.so;", 7, 0x94185bea);
    rawSetBelow(s);
    return 1;
}
