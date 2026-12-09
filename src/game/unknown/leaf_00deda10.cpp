/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the step of a table's traversal after the key on the stack
 * (FUN_00dbc000, leaf_00dbc000.cpp) */
int FUN_00dbc000(lua_State *state); /* derived name */

/* The script base library's "next" (its table at 0x16bc670, name and
 * function in turn): the key and the value after the key it is given in its
 * table argument; two results. */
// NONMATCHING: 30/45, 157 bytes for 156: hksi_hksL_checktable's type test: the base branches twice on (not 9
// or 10) and 5, then (not 9 or 10) and 12 (`test dl, al; jne; and cl, al; jne`), the build joins 5 and 12 in
// one `or` and tests 9 or 10 after (InstCombine's distribution); one typeOf for both gives a `cmov` of 6
// Round 1693E (finding 1690E-2 / 1691E): the two shapes are two inlining histories of ONE check. With
// hksi_hksL_checktable reading the type through hksi_lua_type twice (the general reader, any index) this
// function is equal single-unit (45 instructions, 156 bytes), but the row FUN_00dee3a0 and the drafts FUN_00ddf100 and FUN_00ddedd0
// (the base's three factored sites, `or dl, dil`) then lose their test; a `static inline` forwarder at
// those three sites kept both shapes and was REFUSED (it emits nothing, works only by its linkage through
// the inliner's deferral, Inliner.cpp:351-399). Open: what gives rawset, table.insert and table.maxn the
// check's body run through the unit's passes with the index unknown, under the general reader.
int FUN_00deda10(lua_State *state) /* derived name */
{
    hksi_hksL_checktable(state, 1);
    FUN_00dbc000(state);
    return 2;
}
