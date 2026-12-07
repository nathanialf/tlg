/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scripteval00a2efa0.h"
#include "tlg_game_scriptcall00c89e80.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_string01331840.h"

/* hksi_hksL_loadstring (leaf_00dd5370.cpp) */
int FUN_00dd5370(lua_State *s, HksGlobal::HksCompilerSettings *settings, const char *string);

extern const char D_15a43cf[6];  /* "f%08x" */
extern const char D_15a43d5[10]; /* "evalFuncs" */
extern const char D_15a43df[15]; /* "evalFuncs = {}" */
extern const char D_15a43ee[42]; /* "evalFuncs.%s = function( me, ... )\n%s\nend" */
extern const char D_15a4418[14]; /* "unknown error" */
extern const char D_15a4426[25]; /* "LUAERR: %s\n\tat eval(%s)\n" */

/* derived name: the value of a table under a string key of a known length
 * pushed in the key's place, the table read before the key is pushed */
static inline void getField(lua_State *state, HksObject table, const char *key,
                            size_t length) /* derived name */
{
    FUN_013aacc0(state, key, length);
    const HksObject field = FUN_00db8210(state, table, state->top[-1]);
    HksObject *slot = state->top - 1;
    *slot = field;
    state->top = slot + 1;
}

/* derived names: a piece of script code run as the body of a function of
 * the object under the script functions' lock: the function is kept in the
 * global table evalFuncs (made when there is none) under the name the
 * code's FNV-1a hash gives, defined from the code the first time; then
 * called with the object as `me` and `count` arguments, its int result
 * through `result` (FUN_00a2f370 gives the lock back). Code that does not
 * compile or run is logged, the stack put back and 0 returned. */
// NONMATCHING: 1296/1269 bytes single-unit (3 compiles): the lock, the hash loop, the getfields, the
// loads, the calls and both error paths are the base's. Left: (1) the two type tests read Lua's type
// through the table at 0x151e510 (luaType), which the base folds to the tag itself (`cmp eax, 5`,
// `cmp eax, 6`: InstCombine's compare of a load from a constant table): D_151e510 is declared in every
// unit and defined in none, so it cannot fold here (a data row with its generated contents is the
// lead); (2) the thread's state is read twice in the base, once unconditionally for the stack's depth
// and once under the thread's null test (`xor ebx, ebx; test rax, rax; je; mov rbx, [rax+8]`), not
// CSE'd: here the second is a cmov of the first (both one ScriptThread00ad4580 field); (3) the log's
// first argument is set here (`mov rdi, rbx`), undef in the base (module DeadArgumentElimination).
int FUN_00a2eaa0(Object016b9108 *self, const char *code, int count,
                 const ScriptArgument00a2efa0 *arguments, int *result) /* derived name */
{
    D_5938c40->functions->mutex.lock();
    lua_State *thread = D_5938c40->functions->thread->state;
    const int top = argumentCount(thread);
    lua_State *state = D_5938c40->functions->state();
    unsigned hash = 0x811c9dc5;
    const unsigned length = strlen(code);
    for (unsigned i = 0; i < length; ++i)
        hash = (hash ^ code[i]) * 0x1000193;
    String01331840 name;
    FUN_01331840(&name, D_15a43cf, hash);
    getField(state, state->globalTable, D_15a43d5, sizeof D_15a43d5 - 1);
    if (luaType(hksi_lua_type(state, -1)) != 5) {
        if (FUN_00dd5370(state, &state->global->compilerSettings, D_15a43df))
            logScriptError(state);
        if (FUN_00d95600(state, 0, 0, 0))
            logScriptError(state);
        getField(state, state->globalTable, D_15a43d5, sizeof D_15a43d5 - 1);
    }
    getField(state, state->top[-1], name.text);
    if (luaType(hksi_lua_type(state, -1)) != 6) {
        String01331840 definition;
        FUN_01331840(&definition, D_15a43ee, name.text, code);
        if (FUN_00dd5370(state, &state->global->compilerSettings, definition.text) ||
            FUN_00d95600(state, 0, 0, 0)) {
            logScriptError(state);
            const char *error = stringAtUnchecked(state, -1);
            FUN_00c831d0(state, D_15a4426, error ? error : D_15a4418, code);
            giveBack(top);
            return 0;
        }
        getField(state, state->globalTable, D_15a43d5, sizeof D_15a43d5 - 1);
        getField(state, state->top[-1], name.text);
    }
    FUN_00c89360(thread, self);
    return FUN_00a2f370(count, arguments, result, 1, top);
}
