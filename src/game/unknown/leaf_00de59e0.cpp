/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_gameapi.h"
#include "tlg_hks_string.h"

/* derived name: Lua's lua_call (vm-core.inl's vm_call) */
void FUN_00d95e60(lua_State *s, int nargs, int nresults);

/* derived name: Lua's luaL_findtable: the table under a dotted name below
 * the table at an index pushed (made when missing) */
const char *FUN_00dc1650(lua_State *s, int index, const char *name, int sizeHint);

/* derived name: Lua's lua_setfield(state, index, k) as require writes it:
 * room for two more values, the key pushed and swapped under the value,
 * the table at the index given the value at the key; both popped */
static inline void setFieldAt(lua_State *s, int index, const char *k) /* derived name */
{
    if (s->top + 2 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 2);
    pushString(s, k);
    HksObject *top = s->top;
    const HksObject key = top[-1];
    top[-1] = top[-2];
    top[-2] = key;
    s->top = top;
    FUN_00db84e0(s, indexToHksObjectFast(s, index), top - 2, top - 1);
    s->top -= 2;
}

/* derived name: the package library's "require" (Lua's ll_require, its
 * entry in the table at 0x16bcdc0): the module's value in _LOADED when it
 * is there; else each of package.loaders called with the name until one
 * returns a function (the others' messages joined), _LOADED[name] set to
 * true, the function called with the name and its result stored, or the
 * value _LOADED holds then; "unable to load module" when none loads it */
// NONMATCHING: module only. EQUAL (340 instructions, 1370 bytes) in a mini with hks_assert.cpp
// (round 1780D); with the units of its small callees added (leaf_00db6b20, leaf_00dd38c0,
// hksObject.cpp, leaf_00d94bc0, leaf_00dbe320, leaf_00dbb2e0): 322/340, 1386 bytes: the loaders'
// counter starts at 1 with the entry jumping past its increment, where the base zeroes it before
// FUN_00db9de0 (`xor r13d, r13d`) and increments it at the loop's top. Excluded by bytes: `int i = 0;
// while (i < count)` with `++i` as rawgeti's index (1370 bytes, the loop laid out further off).
// Bisected: EQUAL with hks_assert.cpp and five of the six (all but hksObject.cpp, which defines
// FUN_00db8860, the rawgeti callee, as a draft): that unit's presence at the link moves the counter.
int FUN_00de59e0(lua_State *s)
{
    const char *name = hksi_luaL_checklstring(s, 1, 0);
    setTop(s, 1);
    hksi_lua_getfield(s, LUA_REGISTRYINDEX, "_LOADED");
    hksi_lua_getfield(s, -1, name);
    if (typeAt(s, -1) != 0)
        return 1;
    hksi_lua_pop(s, 1);
    FUN_00dc1650(s, LUA_GLOBALSINDEX, "package.loaders", 0);
    const int count = hksi_lua_objlen(s, 3);
    pushLiteral(s, "", 0, 0x6b6f7265);
    for (int i = 1; i <= count; ++i) {
        hksi_lua_rawgeti(s, 3, i);
        hksi_lua_pushvalue(s, 1);
        FUN_00d95e60(s, 1, 1);
        if (isFunctionAt(s, -1)) {
            hksi_lua_replace(s, 3);
            setTop(s, 3);
            pushBoolean(s, true);
            setFieldAt(s, 2, name);
            pushString(s, name);
            FUN_00d95e60(s, 1, 1);
            if (typeAt(s, -1) != 0) {
                hksi_lua_pushvalue(s, -1);
                setFieldAt(s, 2, name);
            } else {
                hksi_lua_pop(s, 1);
                hksi_lua_getfield(s, 2, name);
            }
            return 1;
        }
        const int type = typeAt(s, -1);
        if (type == 4 || type == 3)
            FUN_00d94bc0(s, 2);
        else
            hksi_lua_pop(s, 1);
    }
    FUN_00dbe320(s, "unable to load module \"%s\":%s", name, stringAtUnchecked(s, -1));
    return 1;
}
