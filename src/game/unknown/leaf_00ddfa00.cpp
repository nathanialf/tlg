/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's lua_lessthan by its values (FUN_00db7230,
 * leaf_00db7230.cpp) */
int FUN_00db7230(lua_State *s, const HksObject *left, const HksObject *right);

/* hksi_lua_call (leaf_00d95e60.cpp) */
void FUN_00d95e60(lua_State *s, int nargs, int nresults);

/* hksi_lua_lessthan (the name from its assertion message), inlined: whether
 * the value at one index is less than the value at another (FUN_00db7230),
 * 0 when either index is outside the frame */
inline int hksi_lua_lessthan(lua_State *s, int index1, int index2)
{
    if (!(s != 0)) {
        hksAssertFailed(0x5238a, "s != NULL", "hksi_lua_lessthan",
                        "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1003);
    }
    HksObject *left;
    HksObject *right;
    const int leftOutside = indexToHksObjectSafe(s, index1, &left);
    const int rightOutside = indexToHksObjectSafe(s, index2, &right);
    if (leftOutside || rightOutside)
        return 0;
    return FUN_00db7230(s, left, right);
}

/* derived name: a sort's comparison (Lua's sort_comp): whether the value at
 * index `a` goes before the one at `b`: by the values themselves when
 * `plain` is set, else by the function that is the frame's second argument,
 * called with both (`b` counted from the top once `a` is pushed) and its
 * result read as a condition. */
int FUN_00ddfa00(lua_State *s, int a, int b, int plain) /* derived name */
{
    if (plain)
        return hksi_lua_lessthan(s, a, b);
    hksi_lua_pushvalue(s, a);
    hksi_lua_pushvalue(s, b < 0 ? b - 1 : b);
    hksi_lua_pushvalue(s, 2);
    hksi_lua_insert(s, -3);
    FUN_00d95e60(s, 2, 1);
    const int result = booleanAtUnchecked(s, -1);
    hksi_lua_pop(s, 1);
    return result;
}
