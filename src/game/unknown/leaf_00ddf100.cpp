/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hks_obj_next by its arguments (leaf_00db9700.cpp) */
void FUN_00db9700(lua_State *state, const HksObject *tbl, HksObject *key, HksObject *value);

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

/* derived name: Lua's lua_tonumber, inlined: the number at an index, 0
 * outside the frame */
static inline float numberAt(lua_State *s, int index)
{
    HksObject *value;
    if (indexToHksObjectSafe(s, index, &value))
        return 0;
    return FUN_00db6f40(s, value);
}

/* The script table library's "maxn" (its table at 0x16bd100, name and
 * function in turn): the largest number among its table argument's keys, 0
 * for none; one result. */
// NONMATCHING: the inlined lua_next (12/133, 501 bytes both): the base stores top+1, tests the key's tag (`test byte [r12+0x10], 0xf; je`) and pops in its own block, the loop's key and value slots invariant (r12, r13); the build speculates the pop into `cmove` and steps top in the loop.
int FUN_00ddf100(lua_State *s) /* derived name */
{
    float max = 0;
    hksi_hksL_checktable(s, 1);
    setTop(s, 1);
    pushNil(s);
    while (next(s, 1)) {
        pop(s, 1);
        if (hksi_lua_type(s, -1) == 3) {
            const float v = numberAt(s, -1);
            if (v > max)
                max = v;
        }
    }
    setTop(s, 0);
    pushNumber(s, max);
    return 1;
}
