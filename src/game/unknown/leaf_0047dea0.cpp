/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_object0047dd90.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_libc.h"

/* derived name: the game's type of each of the VM's tags 0 to 8 (nil 0,
 * boolean 1, number 2, string 3, table 4, function 5, light userdata 6,
 * userdata 7, thread 8; leaf_0047cbc0.cpp) */
extern const int D_151e510[9];

/* derived name: the names of the types, from none (-1) (leaf_00dd38c0.cpp) */
extern const char *const D_16bbfa0[14];

extern const char D_15b37e6[]; /* "\nLUAERR: %s\n" */
extern const char D_15b37d4[]; /* "Lua unknown error" */

/* derived name: Lua's lua_pcall (FUN_00d95600, its body not written) */
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* hksi_lua_typename (the name from its assertion messages), inlined */
static inline const char *hksi_lua_typename(lua_State *s, int tp)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xa01a276, "s != NULL", "hksi_lua_typename",
               "Parameter 's' must be a valid state pointer", HKS_VM_CORE_FILE, 1238);
        __builtin_trap();
    }
    if (!(tp >= -1 && tp < -1 + 14)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xee4233, "tp >= LUA_TNONE && tp < (LUA_TNONE + NUM_TYPE_OBJECTS)",
               "hksi_lua_typename", "Parameter 'tp' is not in the valid range", HKS_VM_CORE_FILE,
               1239);
        __builtin_trap();
    }
    return D_16bbfa0[tp + 1];
}

/* derived name: the type of the value at an index in the game's numbering
 * (D_151e510), -1 outside the frame or for a tag past 8 */
static inline int gameType(lua_State *s, int index)
{
    const int type = typeAtUnchecked(s, index);
    return (unsigned)type <= 8 ? D_151e510[type] : -1;
}

/* derived name: indexToHksObjectFast without its assertion, as the game's
 * own script functions resolve an index (the environment's pseudo-index
 * reads the running function below the frame's base with no test of the
 * stack's bottom, 0x47e09c) */
static inline HksObject *indexToHksObjectFastUnchecked(lua_State *s, int index)
{
    if (index > LUA_REGISTRYINDEX) {
        if (index > 0)
            return s->base + index - 1;
        return s->top + index;
    }
    if (index == LUA_REGISTRYINDEX)
        return &s->global->registry;
    if (index == LUA_GLOBALSINDEX)
        return &s->globalTable;
    HksObject *base = s->base;
    if (index == LUA_ENVIRONINDEX) {
        s->environment.value.pointer =
            static_cast<HksCClosure *>(base[-1].value.pointer)->environment;
        s->environment.type = 5;
        return &s->environment;
    }
    return static_cast<HksCClosure *>(base[-1].value.pointer)->upvalues +
           (LUA_GLOBALSINDEX - index - 1);
}

/* derived names: appends the value at an index to the buffer as text: a
 * table, a function, a light userdata or a thread by its type's name; any
 * other value as the global "tostring" gives it (called with the value, a
 * failed call's message logged, "Lua unknown error" when it reads as no
 * string). Called by slots 2 and 4 of the vtable at 0x16a9dc8 (FUN_0047de90,
 * FUN_0047e310). */
void FUN_0047dea0(Object0047dea0 *self, lua_State *state, int index) /* derived name */
{
    switch (gameType(state, index)) {
    case 4:
    case 5:
    case 6:
    case 8:
        const char *name = hksi_lua_typename(state, typeAtUnchecked(state, index));
        self->buffer->FUN_0047de10(name);
        return;
    }
    const HksObject globals = state->globalTable;
    pushString(state, "tostring");
    const HksObject function = FUN_00db8210(state, globals, state->top[-1]);
    HksObject *top = state->top - 1;
    *top = function;
    state->top = top + 1;
    const HksObject *value = indexToHksObjectFastUnchecked(state, index);
    top = state->top;
    *top = *value;
    state->top = top + 1;
    if (FUN_00d95600(state, 1, 1, 0)) {
        HksObject *message = state->top - 1;
        const char *error = message < state->base ? 0 : FUN_00db6b20(state, message, 0);
        pop(state, 1);
        FUN_00c831d0(state, D_15b37e6, error ? error : D_15b37d4);
    }
    const char *text = toLString(state, -1, 0);
    self->buffer->FUN_0047de10(text);
    pop(state, 1);
}
