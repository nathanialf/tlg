/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: luaL_optinteger by its arguments (leaf_00dc0440.cpp) */
int FUN_00dc0440(lua_State *s, int argument, int def);

/* derived name: the table library's "remove" (Lua's tremove, its entry in
 * the table at 0x16bd100): the element at the position the second argument
 * gives (the last without it) returned, the elements above it moved down
 * one place and the last one cleared; nothing outside 1 to the length */
// NONMATCHING: 394 bytes for 394, 92/110 single-unit (round 1511E, 1 compile): only hksi_hksL_checktable's
// type test differs, the open class of COOKBOOK 0xdeda10 (the base's `or` of two ands kept, the build's
// factored); from the length on the base's.
int FUN_00ddef70(lua_State *s)
{
    hksi_hksL_checktable(s, 1);
    const int n = hksi_lua_objlen(s, 1);
    int pos = FUN_00dc0440(s, 2, n);
    if (!(1 <= pos && pos <= n))
        return 0;
    hksi_lua_rawgeti(s, 1, pos);
    for (; pos < n; ++pos) {
        hksi_lua_rawgeti(s, 1, pos + 1);
        hksi_lua_rawseti(s, 1, pos);
    }
    pushNil(s);
    hksi_lua_rawseti(s, 1, n);
    return 1;
}
