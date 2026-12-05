/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hks_obj_rawset (the name from its assertion message; leaf_00db8af0.cpp) */
void FUN_00db8af0(lua_State *state, const HksObject *tbl, const HksObject *key,
                  const HksObject *value);

/* hksi_lua_rawset (the name from its assertion message; its home
 * lua_impl.inl): the table at an index gets, raw, the value on the stack's
 * top under the key below it, and both are popped */
void FUN_013bd9a0(lua_State *s, int index)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x700f238a, "s != NULL", "hksi_lua_rawset",
               "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1308);
        __builtin_trap();
    }
    const HksObject *table = indexToHksObjectFast(s, index);
    HksObject *top = s->top;
    FUN_00db8af0(s, table, top - 2, top - 1);
    s->top -= 2;
}
