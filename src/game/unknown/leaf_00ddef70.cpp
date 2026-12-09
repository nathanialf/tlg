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
// Round 1693E (finding 1690E-2 / 1691E): the two shapes are two inlining histories of ONE check. With
// hksi_hksL_checktable reading the type through hksi_lua_type twice (the general reader, any index) this
// function is equal single-unit (110 instructions, 394 bytes), but the row FUN_00dee3a0 and the drafts FUN_00ddf100 and FUN_00ddedd0
// (the base's three factored sites, `or dl, dil`) then lose their test; a `static inline` forwarder at
// those three sites kept both shapes and was REFUSED (it emits nothing, works only by its linkage through
// the inliner's deferral, Inliner.cpp:351-399). Open: what gives rawset, table.insert and table.maxn the
// check's body run through the unit's passes with the index unknown, under the general reader.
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
