/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_libc.h"
#include "tlg_game_log.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_game_scriptcall00c89e80.h"
#include "tlg_game_scripteval00a2efa0.h"

/* derived name: Lua's luaL_loadstring (FUN_00dd5370, its body not written):
 * a chunk compiled with the state's compiler settings and pushed */
int FUN_00dd5370(lua_State *s, HksGlobal::HksCompilerSettings *settings, const char *string);

/* hksi_luaL_loadstring (the name from its assertion message, vm-aux.cpp
 * line 1396), inlined */
static inline int hksi_luaL_loadstring(lua_State *s, const char *string)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xa1080006, "s != NULL", "hksi_luaL_loadstring",
               "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 1396);
        __builtin_trap();
    }
    return FUN_00dd5370(s, &s->global->compilerSettings, string);
}

/* derived name: Lua's lua_remove of a value below the top (index below
 * zero), unchecked: the values above it moved down as the VM's remove
 * moves them (HKS_SET_OBJECT, up to the top's own slot) */
static inline void removeBelowTop(lua_State *state, int index) /* derived name */
{
    HksObject *top = state->top;
    for (int i = index; i < 0; ++i)
        HKS_SET_OBJECT(&top[i], &top[i + 1]);
    state->top = top - 1;
}

/* derived name: the tables a path's parts ('.' or ':' between them) name
 * looked up from the index given (the globals), each in place of the one
 * it was found in; the last part returned (`index` then the index of the
 * table it is to be looked up in), null when a part names no table;
 * `method` set when a ':' was met */
static inline char *findTables(lua_State *state, char *path, int &index,
                               bool &method) /* derived name */
{
    for (;;) {
        char *separator = strchr(path, '.');
        if (!separator) {
            separator = strchr(path, ':');
            if (!separator)
                return path;
            method = true;
        }
        *separator = 0;
        getField(state, *indexToHksObjectFast(state, index), path);
        if (typeAtUnchecked(state, -1) != 5)
            return 0;
        if (index == -1)
            removeBelowTop(state, -2);
        else
            index = -1;
        path = separator + 1;
    }
}

/* derived name: the characters that make a name code rather than a path:
 * the space, brackets, parentheses, braces, both quotes and the operators
 * + - * / = ~ (fifteen) */
extern const char D_15b3833[];

// NONMATCHING: 24/436 instructions, 1292 B of 1796 (round 1784C, 3 compiles). (1) The base nests
// the walk's loop: the path where the table below is removed keeps the index unknown (a self-phi:
// two back edges, 0xc8a110 to 0xc8a030 and 0xc8a122 to 0xc8a000) and each inner loop is unswitched
// on `index > LUA_REGISTRYINDEX` (two copies per walk, 0xc8a04f and 0xc8a158; 0xc8a35e and
// 0xc8a451); here the index folds to -1 on that path (one loop), with the index a local or a
// reference alike. (2) The code characters' first is folded (`mov cl, 0x20` at 0xc89ef2, no zero
// test) and the loop not unrolled: D_15b3833's initializer is in the base's module, not in this
// tree. (3) FUN_00c831d0's first argument is undef in the base (module DeadArgumentElimination).
/* FUN_00c89e80 (tlg_game_scriptcall00c89e80.h): a name that holds any of
 * the characters of code is run as a chunk (its error logged); else the
 * function its path names is looked up and, for a method (a ':' in the
 * path), the table it was found in pushed above it as its first argument;
 * then `function` is run with the call's record. derived name */
void FUN_00c89e80(lua_State *state, const Name *name, int (*function)(ScriptCall00c89e80 *),
                  ScriptCall00c89e80 *call)
{
    char path[256];
    if (name->length() > 255)
        return;
    strcpy(path, name->string());
    char *found = 0;
    for (const char *c = D_15b3833; *c; ++c) {
        found = strchr(path, *c);
        if (found)
            break;
    }
    if (found) {
        if (hksi_luaL_loadstring(state, name->string()) || FUN_00d95600(state, 0, -1, 0))
            logScriptError(state);
        return;
    }
    int index = LUA_GLOBALSINDEX;
    bool method = false;
    char *last = findTables(state, path, index, method);
    if (!last)
        return;
    getField(state, *indexToHksObjectFast(state, index), last);
    HksObject *value;
    if (indexToHksObjectUnchecked(state, -1, &value))
        return;
    const int type = value->type & 0xf;
    if (type != 9 && type != 10)
        return;
    if (method) {
        strcpy(path, name->string());
        index = LUA_GLOBALSINDEX;
        findTables(state, path, index, method);
        call->arguments = 1;
    }
    function(call);
}
