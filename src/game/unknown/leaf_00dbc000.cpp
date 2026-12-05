/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hks_obj_next by its arguments (leaf_00ddf100.cpp's declaration): the key
 * replaced by the next key of the table and the value stored after it */
void FUN_00db9700(lua_State *state, const HksObject *tbl, HksObject *key, HksObject *value);

/* Lua's luaB_next by its body (derived name), registered by FUN_00dbe830 as
 * pairs' helper and called by next (FUN_00deda10): the key and the value after
 * the key it is given in its table argument, two nils at the end; two
 * results. */
// NONMATCHING: hksi_hksL_checktable's type test, the class of FUN_00deda10 (the base branches twice
// on (not 9 or 10) and 5, then (not 9 or 10) and 12); written so FUN_00dbe830's address of it is defined
int FUN_00dbc000(lua_State *s) /* derived name */
{
    hksi_hksL_checktable(s, 1);
    setTop(s, 2);
    HksObject *key = s->top - 1;
    FUN_00db9700(s, s->base, key, s->top);
    s->top = key + 2;
    if ((key->type & 0xf) == 0) {
        s->top = key;
        pushNil(s);
        pushNil(s);
    }
    return 2;
}
