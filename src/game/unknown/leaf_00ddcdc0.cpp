/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* Lua's luaB_ipairs by its body (derived name): for a table or structure
 * argument, the iterator in the running function's first upvalue, the
 * argument and the number 0; three results. */
// NONMATCHING: 40/58, 222 bytes for 223: hksi_hksL_checktable's type test, the class of FUN_00deda10: the base
// branches twice on (not 9 or 10) and 5, then (not 9 or 10) and 12; the build joins 5 and 12 in one `or`
// Round 1693E (finding 1690E-2 / 1691E): the two shapes are two inlining histories of ONE check. With
// hksi_hksL_checktable reading the type through hksi_lua_type twice (the general reader, any index) this
// function is equal single-unit (58 instructions, 223 bytes), but the row FUN_00dee3a0 and the drafts FUN_00ddf100 and FUN_00ddedd0
// (the base's three factored sites, `or dl, dil`) then lose their test; a `static inline` forwarder at
// those three sites kept both shapes and was REFUSED (it emits nothing, works only by its linkage through
// the inliner's deferral, Inliner.cpp:351-399). Open: what gives rawset, table.insert and table.maxn the
// check's body run through the unit's passes with the index unknown, under the general reader.
int FUN_00ddcdc0(lua_State *s) /* derived name */
{
    hksi_hksL_checktable(s, 1);
    hksi_lua_pushvalue(s, LUA_GLOBALSINDEX - 1);
    hksi_lua_pushvalue(s, 1);
    pushInteger(s, 0);
    return 3;
}
