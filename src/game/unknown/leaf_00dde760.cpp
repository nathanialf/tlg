/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hks_obj_next by its arguments (leaf_00db9700.cpp) */
void FUN_00db9700(lua_State *state, const HksObject *tbl, HksObject *key, HksObject *value);

/* hksi_lua_call (leaf_00d95e60.cpp) */
void FUN_00d95e60(lua_State *s, int nargs, int nresults);

/* derived name: Lua's lua_next for an argument, inlined: the entry after
 * the key on the stack's top pushed after it (the key replaced), or the key
 * and the value popped and 0 past the last entry */
static inline int next(lua_State *s, int argument)
{
    HksObject *top = s->top;
    FUN_00db9700(s, s->base + (argument - 1), top - 1, top);
    s->top = top + 1;
    if ((top[-1].type & 0xf) == 0) {
        pop(s, 2);
        return 0;
    }
    return 1;
}

/* The script table library's "foreach" (its table at 0x16bd100, name and
 * function in turn): the function argument called with each key and value
 * of the table argument until it returns a value other than nil, which is
 * returned; no result when every call returns nil. */
// NONMATCHING: the inlined lua_next as FUN_00ddf100's (5/120, 460 against 458 bytes): the base's exit pop in its own block and the state in r14 with r13 saved, the build's pop a `cmove` and the state in r15.
int FUN_00dde760(lua_State *s) /* derived name */
{
    hksi_luaL_checktype(s, 1, 5, "table");
    hksi_luaL_checktype(s, 2, 6, "function");
    setTop(s, 2);
    pushNil(s);
    while (next(s, 1)) {
        hksi_lua_pushvalue(s, 2);
        hksi_lua_pushvalue(s, -3);
        hksi_lua_pushvalue(s, -3);
        FUN_00d95e60(s, 2, 1);
        if (typeAt(s, -1) != 0)
            return 1;
        pop(s, 2);
    }
    return 0;
}
