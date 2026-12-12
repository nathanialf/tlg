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

/* derived names: the GUI script functions, each under the name the VM is given for it */
int FUN_00e70a20(lua_State *state); /* "GUI_SetShader" */
int FUN_00e70cc0(lua_State *state); /* "GUI_SetTexture" */
int FUN_00e70e10(lua_State *state); /* "GUI_SetBlendMode" */
int FUN_00e71080(lua_State *state); /* "GUI_DrawTexture" */
int FUN_00e711a0(lua_State *state); /* "GUI_DrawScaledTexture" */
int FUN_00e71310(lua_State *state); /* "GUI_DrawSubTexture" */
int FUN_00e71780(lua_State *state); /* "GUI_LoadFont" */
int FUN_00e71790(lua_State *state); /* "GUI_DrawText" */
int FUN_00e71520(lua_State *state); /* "GUI_DrawSubTextureEx" */

/* FUN_00e71b00: the GUI script functions registered as globals (the state's
 * null test made once, before the first). derived name */
// NONMATCHING: module only, and only once FUN_00e71790 ("GUI_DrawText") has
// a unit: 330/332 in a module of this unit and the units of the seven
// registered functions that have one; the eighth site takes the address of
// a function no unit defines, and its `lea rsi` is then scheduled before the
// pop of the seventh (`add qword [rbx+0x48], -0x20`), after it in the base.
// The row FUN_00e72800 shows the same in a module without its third
// function's unit and is equal with it. Round 1764D.
void FUN_00e71b00(lua_State *s)
{
    lua_register(s, "GUI_SetShader", FUN_00e70a20);
    lua_register(s, "GUI_SetTexture", FUN_00e70cc0);
    lua_register(s, "GUI_SetBlendMode", FUN_00e70e10);
    lua_register(s, "GUI_DrawTexture", FUN_00e71080);
    lua_register(s, "GUI_DrawScaledTexture", FUN_00e711a0);
    lua_register(s, "GUI_DrawSubTexture", FUN_00e71310);
    lua_register(s, "GUI_LoadFont", FUN_00e71780);
    lua_register(s, "GUI_DrawText", FUN_00e71790);
    lua_register(s, "GUI_DrawSubTextureEx", FUN_00e71520);
}
