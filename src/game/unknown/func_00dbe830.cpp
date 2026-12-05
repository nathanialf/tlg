/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"

typedef int (*lua_CFunction)(lua_State *state);

/* derived names: the base library's C functions, its table's entries
 * (0x16bc680, registered in the globals) */
int FUN_00dbe590(lua_State *state); /* derived name */
int FUN_00deda10(lua_State *state); /* derived name */
int FUN_00dedab0(lua_State *state); /* derived name */
int FUN_00dedaf0(lua_State *state); /* derived name */
int FUN_00dedbc0(lua_State *state); /* derived name */
int FUN_00dedd30(lua_State *state); /* derived name */
int FUN_00dedf90(lua_State *state); /* derived name */
int FUN_00dee190(lua_State *state); /* derived name */
int FUN_00dee290(lua_State *state); /* derived name */
int FUN_00dee3a0(lua_State *state); /* derived name */
int FUN_00dee4c0(lua_State *state); /* derived name */
int FUN_00dee5d0(lua_State *state); /* derived name */
int FUN_00dee740(lua_State *state); /* derived name */
int FUN_00dbe120(lua_State *state); /* derived name */
int FUN_00dee8f0(lua_State *state); /* derived name */
int FUN_00dbe1e0(lua_State *state); /* derived name */
int FUN_00deeac0(lua_State *state); /* derived name */
int FUN_00deec70(lua_State *state); /* derived name */
int FUN_00def340(lua_State *state); /* derived name */
int FUN_00def430(lua_State *state); /* derived name */
int FUN_00def540(lua_State *state); /* derived name */
int FUN_00def690(lua_State *state); /* derived name */
int FUN_00def9b0(lua_State *state); /* derived name */
int FUN_00defd60(lua_State *state); /* derived name */
int FUN_00dbe6c0(lua_State *state); /* derived name */

static const HksLibraryEntry D_16bc680[26] = {
#include "gen/D_16bc680.inc"
};

/* derived names: the coroutine library's C functions, its table's entries
 * (0x16bc820) */
int FUN_00decbe0(lua_State *state); /* derived name */
int FUN_00decd20(lua_State *state); /* derived name */
int FUN_00deceb0(lua_State *state); /* derived name */
int FUN_00decef0(lua_State *state); /* derived name */
int FUN_00ded030(lua_State *state); /* derived name */
int FUN_00ded070(lua_State *state); /* derived name */
int FUN_00ded280(lua_State *state); /* derived name */
int FUN_00ded3d0(lua_State *state); /* derived name */

static const HksLibraryEntry D_16bc820[9] = {
#include "gen/D_16bc820.inc"
};

void FUN_00ddc6b0(lua_State *state, const char *name, const HksLibraryEntry *entries,
                  int count); /* derived name */

/* derived names: Lua's auxopen (leaf_00ddccd0.cpp) and the iterators it
 * registers with their helpers: pairs (FUN_00ddcbf0) with next's step
 * (FUN_00dbc000), ipairs (FUN_00ddcdc0) with its step (FUN_00dbbf40), hpairs
 * (FUN_00ddcea0) with the helper the VM loop runs inline (FUN_00dbc130) */
void FUN_00ddccd0(lua_State *s, lua_CFunction function, const char *name, lua_CFunction helper,
                  const char *helperName);
int FUN_00ddcbf0(lua_State *state); /* derived name */
int FUN_00ddcdc0(lua_State *state); /* derived name */
int FUN_00ddcea0(lua_State *state); /* derived name */
int FUN_00dbc000(lua_State *state); /* derived name */
int FUN_00dbbf40(lua_State *state); /* derived name */
int FUN_00dbc130(lua_State *state); /* derived name */

/* derived names: opens the script base library (Lua's luaopen_base, timed as
 * an API call): its functions registered in the globals, pairs, ipairs and
 * hpairs with their helpers, the globals as "_G", the VM's version as
 * "_VERSION", then the library "coroutine"; returns two results. A C
 * function itself, in the table of library openers at 0x16bd1a0. */
int FUN_00dbe830(lua_State *s)
{
    HksApiTimer timer(s);
    hksi_lua_pushvalue(s, LUA_GLOBALSINDEX);
    FUN_00ddc6b0(s, 0, D_16bc680, 1);
    FUN_00ddccd0(s, FUN_00ddcbf0, "pairs", FUN_00dbc000, "pairs helper");
    FUN_00ddccd0(s, FUN_00ddcdc0, "ipairs", FUN_00dbbf40, "ipairs helper");
    FUN_00ddccd0(s, FUN_00ddcea0, "hpairs", FUN_00dbc130, "next helper");
    pushLiteral(s, "_G", 2, 0x29090168);
    hksi_lua_pushvalue(s, LUA_GLOBALSINDEX);
    hksi_lua_settable(s, LUA_GLOBALSINDEX);
    pushLiteral(s, "_VERSION", 8, 0x6a79c2f4);
    pushLiteral(s, "2013.3.0 r14332", 15, 0xed849640);
    hksi_lua_settable(s, LUA_GLOBALSINDEX);
    FUN_00ddc6b0(s, "coroutine", D_16bc820, 1);
    return 2;
}
