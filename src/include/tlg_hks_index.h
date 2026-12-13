/* src/include/tlg_hks_index.h: the stack index resolved as the game's own
 * script functions resolve it, with no assertion (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_HKS_INDEX_H
#define TLG_HKS_INDEX_H

#include "tlg_hks.h"

/* derived name: indexToHksObjectFast without its assertion, as the game's
 * own script functions resolve an index (the environment's pseudo-index
 * reads the running function below the frame's base with no test of the
 * stack's bottom): the body twice in the base, FUN_0047dea0 (0x47e09c) and
 * FUN_0046de30 (0x46dfe6) */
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

/* derived name: Lua's lua_settable as the game's own script functions
 * call it, over the index above: the table at the index given the stack's
 * top value under the key below it, both popped. Defined out of line
 * (lua_settable.cpp), as hksi_lua_gettop is (tlg_hks_gettop.h): the link
 * inlines it and the executable keeps no copy; the unit's own passes see a
 * call, so a loop around it keeps the index's tests inside (FUN_0046de30:
 * the tests of the invariant index at 0x46dfe6 in the loop's body) */
void lua_settable(lua_State *s, int index);

#endif
