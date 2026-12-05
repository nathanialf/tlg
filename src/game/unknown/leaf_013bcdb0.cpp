/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's getfenv of a value written to `environment`
 * (FUN_00db7b30, leaf_00db7b30.cpp) */
void FUN_00db7b30(lua_State *state, const HksObject *object, HksObject *environment);

/* hksi_lua_getfenv (the name from its assertion message; its home
 * lua_impl.inl): the environment of the value at an index pushed, nil when
 * the index reaches no value */
void FUN_013bcdb0(lua_State *s, int index)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x8238a, "s != NULL", "hksi_lua_getfenv",
               "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1060);
        __builtin_trap();
    }
    HksObject *value;
    if (indexToHksObjectSafe(s, index, &value)) {
        pushNil(s);
        return;
    }
    HksObject *top = s->top;
    FUN_00db7b30(s, value, top);
    s->top = top + 1;
}
