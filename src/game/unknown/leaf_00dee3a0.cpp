/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hks_obj_rawset (leaf_00db8af0.cpp) */
void FUN_00db8af0(lua_State *state, const HksObject *tbl, const HksObject *key,
                  const HksObject *value);

/* derived name: Lua's lua_rawset, inlined: the table at an index gets the
 * value on the stack's top under the key below it, raw; both popped (the
 * other callers of FUN_00db8af0, 0xd9a3b3 and 0xe6a1fa, pass the table at
 * -3, `lea rsi, [rax - 0x30]`) */
static inline void rawSet(lua_State *s, int index)
{
    HksObject *table = indexToHksObjectFast(s, index);
    HksObject *top = s->top;
    FUN_00db8af0(s, table, top - 2, top - 1);
    s->top -= 2;
}

/* derived name: the base library's "rawset" (its entry in the table at
 * 0x16bc680): the table argument gets the third argument under the second,
 * raw; no result */
int FUN_00dee3a0(lua_State *s)
{
    hksi_hksL_checktable(s, 1);
    luaL_checkany(s, 2);
    luaL_checkany(s, 3);
    setTop(s, 3);
    rawSet(s, -3);
    return 0;
}
