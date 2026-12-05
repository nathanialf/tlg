/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: an object's metatable set to a table (FUN_00d971b0; the
 * signature tlg_lua_bindings.h declares) */
void FUN_00d971b0(lua_State *state, HksObject *object, HksObject *table);

/* hksi_lua_setmetatable (the name from its assertion message; its home
 * lua_impl.inl): the value at an index given the stack's top value as its
 * metatable, which is popped; nothing done when the index reaches no value */
void FUN_00ddb270(lua_State *s, int index)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x200f238a, "s != NULL", "hksi_lua_setmetatable",
               "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1216);
        __builtin_trap();
    }
    HksObject *object;
    if (indexToHksObjectSafe(s, index, &object))
        return;
    FUN_00d971b0(s, object, s->top - 1);
    --s->top;
}
