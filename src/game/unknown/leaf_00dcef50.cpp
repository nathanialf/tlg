/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the state a script function's dump writes through: the
 * state first (the writer and its data at +0x10 and +0x20, FUN_00dcede0) */
struct HksDumpState {
    lua_State *state;
};

/* hksi_lua_rawget (the name from its assertion message), inlined: the
 * table at an index read under the key on the stack's top, the key
 * replaced by the value */
inline void hksi_lua_rawget(lua_State *s, int index)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x500f238a, "s != NULL", "hksi_lua_rawget",
               "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1276);
        __builtin_trap();
    }
    const HksObject *table = indexToHksObjectFast(s, index);
    HksObject *key = s->top - 1;
    FUN_00db8650(s, table, key, key);
}

/* derived name: Lua's lua_touserdata by an index: a light userdata (tag 2)
 * as it is, a full userdata's (tag 7) value past its block, else null (the
 * case written first is tested last: the base compares 2 first) */
inline void *touserdataAt(lua_State *s, int index)
{
    HksObject *object;
    if (indexToHksObjectSafe(s, index, &object))
        return 0;
    const int type = object->type & 0xf;
    if (type == 7)
        return static_cast<char *>(object->value.pointer) + sizeof(HksUserdata);
    if (type == 2)
        return object->value.pointer;
    return 0;
}

/* derived name: the userdata the table in the dump's second argument keeps
 * under the value on the stack's top (pushed again as the key), the stack
 * left as it was */
void *FUN_00dcef50(HksDumpState *D) /* derived name */
{
    hksi_lua_pushvalue(D->state, -1);
    hksi_lua_rawget(D->state, 2);
    void *userdata = touserdataAt(D->state, -1);
    hksi_lua_pop(D->state, 1);
    return userdata;
}
