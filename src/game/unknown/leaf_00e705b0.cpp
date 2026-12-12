/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* hksi_hks_pushnamedcclosure (the name from its assertion message,
 * vm-core.cpp line 1118), inlined, and a C function registered as a global
 * under its name (Lua's lua_register), as leaf_00c89b70.cpp and
 * leaf_00e72800.cpp have them: the closure pushed, then stored in the
 * globals' table under the name's string, both popped */
void FUN_00dd6ba0(lua_State *s, int (*function)(lua_State *state), int upvalueCount,
                  const char *name, int unknown4, int unknown5);

static inline void hksi_hks_pushnamedcclosure(lua_State *s, int (*function)(lua_State *state),
                                              const char *name)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x1aa1ab76, "s != NULL", "hksi_hks_pushnamedcclosure",
               "Parameter 's' must be a valid state pointer", HKS_VM_CORE_FILE, 1118);
        __builtin_trap();
    }
    FUN_00dd6ba0(s, function, 0, name, 0, 0);
}

static inline void lua_register(lua_State *s, const char *name, int (*function)(lua_State *state))
{
    hksi_hks_pushnamedcclosure(s, function, name);
    if (s->top + 2 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 2);
    pushString(s, name);
    HksObject *top = s->top;
    const HksObject key = top[-1];
    top[-1] = top[-2];
    top[-2] = key;
    s->top = top;
    FUN_00db84e0(s, &s->globalTable, top - 2, top - 1);
    s->top -= 2;
}

/* derived names: the file script functions, each under the name the VM is given for it */
int FUN_00e6f330(lua_State *state); /* "FileExists" */
int FUN_00e6f430(lua_State *state); /* "EnumerateDirectory" */
int FUN_00e6fc80(lua_State *state); /* "SVNFile" */
int FUN_00e6fc90(lua_State *state); /* "Load" */
int FUN_00e70120(lua_State *state); /* "EnumerateDataFiles" */
int FUN_00e70540(lua_State *state); /* "GetDataPath" */
int FUN_00e70530(lua_State *state); /* "FlushResourceCache" */

/* FUN_00e705b0: the file script functions registered as globals (the state's
 * null test made once, before the first). derived name */
// NONMATCHING: module only: 260/266 and 1128 bytes of 1128 in a mini with the units of the four
// registered functions that have one (round 1766D): the three sites of the functions with no unit
// yet (FUN_00e6f430, FUN_00e6fc90, FUN_00e70120) load the function's address before the stack's
// `add qword [rbx+0x48], -0x20` where the base has it after, as the row FUN_00e72800 does in a
// mini that leaves a registered function out: equal once the three have units
void FUN_00e705b0(lua_State *s)
{
    lua_register(s, "FileExists", FUN_00e6f330);
    lua_register(s, "EnumerateDirectory", FUN_00e6f430);
    lua_register(s, "SVNFile", FUN_00e6fc80);
    lua_register(s, "Load", FUN_00e6fc90);
    lua_register(s, "EnumerateDataFiles", FUN_00e70120);
    lua_register(s, "GetDataPath", FUN_00e70540);
    lua_register(s, "FlushResourceCache", FUN_00e70530);
}
