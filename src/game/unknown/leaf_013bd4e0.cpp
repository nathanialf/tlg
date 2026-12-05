/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hksi_lua_getmetatable (the name from its assertion message; its home
 * lua_impl.inl): the metatable of the value at an index pushed (1), else
 * nothing pushed (0, also when the index reaches no value) */
int FUN_013bd4e0(lua_State *s, int index)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x100f238a, "s != NULL", "hksi_lua_getmetatable",
               "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1192);
        __builtin_trap();
    }
    HksObject *value;
    if (indexToHksObjectSafe(s, index, &value))
        return 0;
    HksObject *top = s->top;
    if (!FUN_00d96dd0(s, value, top))
        return 0;
    s->top = top + 1;
    return 1;
}
