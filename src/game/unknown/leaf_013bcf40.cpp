/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hks_obj_next (the name from its assertion messages; leaf_00db9700.cpp) */
void FUN_00db9700(lua_State *state, const HksObject *tbl, HksObject *key, HksObject *value);

/* hksi_lua_next (the name from its assertion message; its home
 * lua_impl.inl): the entry after the key on the stack's top of the table at
 * an index, the key replaced by the next one and its value pushed (1); past
 * the last entry the key is popped (0) */
int FUN_013bcf40(lua_State *s, int index)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x800f238a, "s != NULL", "hksi_lua_next",
               "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1373);
        __builtin_trap();
    }
    const HksObject *table = indexToHksObjectFast(s, index);
    HksObject *top = s->top;
    HksObject *key = top - 1;
    FUN_00db9700(s, table, key, top);
    s->top = top + 1;
    if ((key->type & 0xf) == 0) {
        s->top -= 2;
        return 0;
    }
    return 1;
}
