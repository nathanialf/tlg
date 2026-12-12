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

/* derived names: the sound script functions, each under the name the VM is given for it */
int FUN_00e7cc70(lua_State *state); /* "SoundPlay" */
int FUN_00e7ce80(lua_State *state); /* "SoundStop" */
int FUN_00e7ced0(lua_State *state); /* "SoundSetMasterVolume" */
int FUN_00e7cff0(lua_State *state); /* "SoundSetPause" */
int FUN_00e7d050(lua_State *state); /* "SoundSetPauseSystem" */
int FUN_00e7cf20(lua_State *state); /* "SoundSetCategoryVolume" */
int FUN_00e7d0b0(lua_State *state); /* "SoundGetCategoryVolume" */
int FUN_00e7d120(lua_State *state); /* "SoundSetVariable" */
int FUN_00e7d1a0(lua_State *state); /* "SoundSetCurrentListener" */
int FUN_00e7cfa0(lua_State *state); /* "SoundSetSlowDisabled" */
int FUN_00e7d320(lua_State *state); /* "SoundGetParams" */
int FUN_00e7d3d0(lua_State *state); /* "SoundToolGetNumSoundFx" */
int FUN_00e7d450(lua_State *state); /* "SoundToolGetSoundFxName" */
int FUN_00e7d500(lua_State *state); /* "SoundToolReleaseResource" */
int FUN_00e7d530(lua_State *state); /* "SoundGetNumActiveInstance" */

/* FUN_00e7d5a0: the sound script functions registered as globals (the state's
 * null test made once, before the first). derived name */
void FUN_00e7d5a0(lua_State *s)
{
    lua_register(s, "SoundPlay", FUN_00e7cc70);
    lua_register(s, "SoundStop", FUN_00e7ce80);
    lua_register(s, "SoundSetMasterVolume", FUN_00e7ced0);
    lua_register(s, "SoundSetPause", FUN_00e7cff0);
    lua_register(s, "SoundSetPauseSystem", FUN_00e7d050);
    lua_register(s, "SoundSetCategoryVolume", FUN_00e7cf20);
    lua_register(s, "SoundGetCategoryVolume", FUN_00e7d0b0);
    lua_register(s, "SoundSetVariable", FUN_00e7d120);
    lua_register(s, "SoundSetCurrentListener", FUN_00e7d1a0);
    lua_register(s, "SoundSetSlowDisabled", FUN_00e7cfa0);
    lua_register(s, "SoundGetParams", FUN_00e7d320);
    lua_register(s, "SoundToolGetNumSoundFx", FUN_00e7d3d0);
    lua_register(s, "SoundToolGetSoundFxName", FUN_00e7d450);
    lua_register(s, "SoundToolReleaseResource", FUN_00e7d500);
    lua_register(s, "SoundGetNumActiveInstance", FUN_00e7d530);
}
