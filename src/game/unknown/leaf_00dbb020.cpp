/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_profiler.h"
#include "tlg_hks_table.h"

/* derived names: Lua's luaH_new (leaf_00d9c340.cpp) and the table's array
 * part set from values, its keys first to last (leaf_00dbb1c0.cpp) */
void *FUN_00d9c340(lua_State *state, int arrayCount, int hashCount);
void FUN_00dbb1c0(HksTable *table, lua_State *s, int first, int last, const HksObject *values);

/* derived names: the table of a call's varargs (Lua 5.1's adjust_varargs
 * under LUA_COMPAT_VARARG): the profiler given a record of tag 0x2e, a
 * table made with room for the running record's varargs and one key, put
 * in the argument's slot, its key "n" (the global's name at index 20) set
 * to their count and its array part to the values */
// NONMATCHING: 230 bytes for 413, 23/109 single-unit and in a mini with leaf_00d9c340.cpp (round 1511E, 2
// compiles): the base inlines luaH_new (FUN_00d9c340, a matched row, 350 bytes) with the counts given;
// this build calls it, in its own unit too. Waits on where luaH_new's body is inline (its header).
void FUN_00dbb020(HksCallInfo **callInfos, lua_State *s, HksObject *arg,
                  const HksObject *values) /* derived name */
{
    if (Writer00dcaee0 *writer = s->global->profiler) {
        FUN_013bcc20(writer, 0x2e);
        if (writer->buffer->full)
            FUN_00dca5c0(writer, 0);
    }
    const int count = callInfos[2]->unknown12;
    HksTable *table = static_cast<HksTable *>(FUN_00d9c340(s, count, 1));
    arg->value.pointer = table;
    arg->type = 5;
    HksObject n;
    n.type = 3;
    n.value.number = float(count);
    FUN_00d9c0e0(table, s, &s->global->unknown208[20], &n);
    FUN_00dbb1c0(table, s, 1, count, values);
}
