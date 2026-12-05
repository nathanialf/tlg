/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived names: the base library's load's state for its reader: the
 * registry references of the slot that keeps the last piece read and of
 * the reader function (as leaf_00deff10.cpp names them) */
struct LoadReaderRefs {
    int pieceRef;
    int functionRef;
};

typedef const char *(*LoadReader00dee8f0)(lua_State *s, LoadReaderRefs *refs,
                                          size_t *size); /* derived name */

/* derived names: Lua's luaL_optlstring (FUN_00dd50c0), luaL_ref and
 * luaL_unref in the registry (FUN_00d919f0, FUN_00d92240), lua_load under
 * the compiler's settings (FUN_00dcdf60) and the reader (FUN_00deff10,
 * leaf_00deff10.cpp) */
const char *FUN_00dd50c0(lua_State *state, int argument, const char *def, size_t *length);
int FUN_00d919f0(lua_State *s, int table);
void FUN_00d92240(lua_State *s, int ref);
int FUN_00dcdf60(lua_State *s, HksGlobal::HksCompilerSettings *settings, LoadReader00dee8f0 reader,
                 LoadReaderRefs *refs, const char *chunkname);
const char *FUN_00deff10(lua_State *s, LoadReaderRefs *refs, size_t *size);

/* derived name: Lua's luaB_load, the base library's "load" (its entry in
 * the table at 0x16bc760): a chunk compiled from the pieces the function
 * argument returns, named by the second argument ("=(load)" by default);
 * on failure nil and the message */
int FUN_00dee8f0(lua_State *state) /* derived name */
{
    const char *chunkname = FUN_00dd50c0(state, 2, "=(load)", 0);
    hksi_luaL_checktype(state, 1, 6, "function");
    LoadReaderRefs refs;
    FUN_013aacc0(state, "", 0);
    refs.pieceRef = FUN_00d919f0(state, LUA_REGISTRYINDEX);
    pushValue(state, 1);
    refs.functionRef = FUN_00d919f0(state, LUA_REGISTRYINDEX);
    const int status =
        FUN_00dcdf60(state, &state->global->compilerSettings, FUN_00deff10, &refs, chunkname);
    FUN_00d92240(state, refs.pieceRef);
    FUN_00d92240(state, refs.functionRef);
    if (status == 0)
        return 1;
    pushNil(state);
    hksi_lua_insert(state, -2);
    return 2;
}
