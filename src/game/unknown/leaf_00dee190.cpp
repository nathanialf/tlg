/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's lua_rawequal by its operands (leaf_00db79f0.cpp) */
int FUN_00db79f0(lua_State *state, const HksObject *a, const HksObject *b);

/* derived name: Lua's lua_rawequal by its arguments, inlined: whether the
 * values at two indices are raw equal (FUN_00db79f0), false when either is
 * outside the frame */
inline int rawEqual(lua_State *s, int index1, int index2)
{
    HksObject *o1;
    HksObject *o2;
    const int outside1 = indexToHksObjectSafe(s, index1, &o1);
    const int outside2 = indexToHksObjectSafe(s, index2, &o2);
    return outside1 || outside2 ? 0 : FUN_00db79f0(s, o1, o2);
}

/* derived name: the base library's "rawequal" (its entry in the table at
 * 0x16c06f8): both arguments required, whether they are raw equal; one
 * result */
// NONMATCHING: register assignment only: the base keeps the state in r14 and the outside test's
// flag in bl (two saved registers and a 16-byte frame), the build the state in rbx; the
// frame's base in rcx where the build has rsi; the code is otherwise the base's.
// Round 2138C: the whole difference is the first value's select: the base's is
// select(base < top, base, null) (`xor esi, esi; cmovb rsi, rcx`), the build's
// select(base >= top, null, base); the link IR edited to the base's form gives the base's
// function exactly. Both selects are formed inside indexToHksObjectSafe (tlg_hks.h) before it
// is inlined; InstCombineSelect.cpp:1199 swaps a select on `xor c, true` only while the
// compare has a second use. Lead: what gives the first lookup's compare a second use.
int FUN_00dee190(lua_State *s)
{
    luaL_checkany(s, 1);
    luaL_checkany(s, 2);
    pushBoolean(s, rawEqual(s, 1, 2));
    return 1;
}
