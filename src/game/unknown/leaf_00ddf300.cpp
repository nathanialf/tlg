/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: sorts a table's values from one index to another, by the
 * function at argument 2 unless told there is none (Lua's auxsort by its
 * arguments; its body not written) */
void FUN_00ddf580(lua_State *s, int first, int last, int plain);

/* derived name: whether the value at an index is nil, as an int (0 when
 * the index reaches no value) */
static inline int isNilAt(lua_State *s, int index)
{
    HksObject *value;
    if (indexToHksObjectSafe(s, index, &value))
        return 0;
    return (value->type & 0xf) == 0;
}

/* The script table library's "sort" (its table at 0x16bd100, name and
 * function in turn): its table argument's values sorted when there are two
 * or more, by the second argument, which must be nil or a function (the
 * message is a fact); no result. */
// NONMATCHING: 76/94, 345 bytes both: hksi_hksL_checktable's type test only (FUN_00ddf4a0's class: the base
// branches twice, on (not 9 or 10) and 5, then (not 9 or 10) and 12; the build joins 5 and 12 in one `or`)
// Round 1693E (finding 1690E-2 / 1691E): the two shapes are two inlining histories of ONE check. With
// hksi_hksL_checktable reading the type through hksi_lua_type twice (the general reader, any index) this
// function is equal single-unit (94 instructions, 345 bytes), but the row FUN_00dee3a0 and the drafts FUN_00ddf100 and FUN_00ddedd0
// (the base's three factored sites, `or dl, dil`) then lose their test; a `static inline` forwarder at
// those three sites kept both shapes and was REFUSED (it emits nothing, works only by its linkage through
// the inliner's deferral, Inliner.cpp:351-399). Open: what gives rawset, table.insert and table.maxn the
// check's body run through the unit's passes with the index unknown, under the general reader.
int FUN_00ddf300(lua_State *s) /* derived name */
{
    hksi_hksL_checktable(s, 1);
    const size_t count = hksi_lua_objlen(s, 1);
    if (count >= 2) {
        setTop(s, 2);
        if (!(typeAt(s, 2) == 0 || hksi_lua_type(s, 2) == 6))
            FUN_00dd3450(s, 2, "function expected");
        FUN_00ddf580(s, 1, count, isNilAt(s, 2));
    }
    return 0;
}
