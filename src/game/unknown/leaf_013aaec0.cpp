/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: the stack's top value copied to `object`; the value's place */
static inline HksObject *storeTop(lua_State *s, HksObject *object)
{
    HksObject *value = s->top - 1;
    *object = *value;
    return value;
}

void FUN_00db3c80(lua_State *state, int code); /* derived name */

/* FUN_013aaec0: Lua's lua_replace as the VM writes it with no assertion:
 * for the environment's index, an error without a calling function ("no
 * calling environment", FUN_00db3c80 with -100); the stack's top value
 * moved to the index, the running function's environment set from it for
 * the environment's, and the object holding the slot barriered (the
 * running function for the environment and an upvalue, the state for the
 * globals, the main thread for the registry); the top popped (the
 * environment's case as func_00dbeb50.cpp inlines it). derived name */
// NONMATCHING: 398 bytes against 391 (round 2174B): the globals' case tested before the registry's is the
// base's order, and so are the copy and its barrier written per index. Left: the address of the top for the
// last store (`lea r15, [rbx + 0x48]`) is made once before the registry's test in the base (0x13aafa8) and
// in each of the two last cases here, and in a register of its own (`lea r15`, not `add rbx; mov r15,
// rbx`) for a positive index; the exit's block lies before the upvalue's case there.
void FUN_013aaec0(lua_State *s, int index)
{
    if (index == LUA_ENVIRONINDEX && callDepth(s) < 0) {
        pushString(s, "no calling environment");
        FUN_00db3c80(s, -100);
    }
    HksObject *value;
    if (index > LUA_REGISTRYINDEX) {
        value = storeTop(s, index > 0 ? s->base + index - 1 : s->top + index);
    } else if (index == LUA_GLOBALSINDEX) {
        value = storeTop(s, &s->globalTable);
        FUN_00db9c70(s, reinterpret_cast<HksGcObject *>(s), value);
    } else if (index == LUA_REGISTRYINDEX) {
        value = storeTop(s, &s->global->registry);
        FUN_00db9c70(s, reinterpret_cast<HksGcObject *>(s->global->mainThread), value);
    } else if (index == LUA_ENVIRONINDEX) {
        s->environment.value.pointer =
            static_cast<HksCClosure *>(s->base[-1].value.pointer)->environment;
        s->environment.type = 5;
        value = storeTop(s, &s->environment);
        HksCClosure *function = static_cast<HksCClosure *>(s->base[-1].value.pointer);
        function->environment = value->value.pointer;
        FUN_00db9c70(s, reinterpret_cast<HksGcObject *>(function), value);
    } else {
        value = storeTop(s, static_cast<HksCClosure *>(s->base[-1].value.pointer)->upvalues +
                                (LUA_GLOBALSINDEX - index - 1));
        FUN_00db9c70(s, static_cast<HksGcObject *>(s->base[-1].value.pointer), value);
    }
    s->top = value;
}
