/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: indexToHksObjectFast (tlg_hks.h) with no assertion, as
 * leaf_00c89ca0.cpp's lua_getfield resolves an index (leaf_013aab50.cpp's) */
static inline HksObject *indexToObject(lua_State *s, int index)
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
    /* the running function, below the frame's base */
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

void FUN_00db3c80(lua_State *state, int code); /* derived name */

/* FUN_013aaec0: Lua's lua_replace as the VM writes it with no assertion:
 * for the environment's index, an error without a calling function ("no
 * calling environment", FUN_00db3c80 with -100); the stack's top value
 * moved to the index, the running function's environment set from it for
 * the environment's, and the object holding the slot barriered (the
 * running function for the environment and an upvalue, the state for the
 * globals, the main thread for the registry); the top popped (the
 * environment's case as func_00dbeb50.cpp inlines it). derived name */
// NONMATCHING: 27/104, 400 bytes against 391: the base gives every pseudo-index its own copy of the top
// value and its barrier call straight after (jump-threaded); here the stack slots and the upvalues share
// one copy and then run the three index tests. Tried: the upvalue test first (364 bytes, the globals and
// registry then merged with the stack) and a switch over the index (415). Lead: the copy written in each
// case of the index resolution rather than after a shared indexToObject.
void FUN_013aaec0(lua_State *s, int index)
{
    if (index == LUA_ENVIRONINDEX && callDepth(s) < 0) {
        pushString(s, "no calling environment");
        FUN_00db3c80(s, -100);
    }
    HksObject *object = indexToObject(s, index);
    HksObject *value = s->top - 1;
    *object = *value;
    if (index == LUA_ENVIRONINDEX) {
        HksCClosure *function = static_cast<HksCClosure *>(s->base[-1].value.pointer);
        function->environment = value->value.pointer;
        FUN_00db9c70(s, reinterpret_cast<HksGcObject *>(function), value);
    } else if (index == LUA_GLOBALSINDEX) {
        FUN_00db9c70(s, reinterpret_cast<HksGcObject *>(s), value);
    } else if (index == LUA_REGISTRYINDEX) {
        FUN_00db9c70(s, reinterpret_cast<HksGcObject *>(s->global->mainThread), value);
    } else if (index < LUA_GLOBALSINDEX) {
        FUN_00db9c70(s, static_cast<HksGcObject *>(s->base[-1].value.pointer), value);
    }
    s->top = value;
}
