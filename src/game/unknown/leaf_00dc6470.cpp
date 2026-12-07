/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's lua_call (leaf_00d95e60.cpp) */
void FUN_00d95e60(lua_State *s, int nargs, int nresults);

/* derived name: finalizes a userdata: its metatable's __gc (event 15: a
 * structure's through FUN_00dc74e0, a table's under the global's name of
 * it) is called on a thread with the userdata, and the collector's weight
 * of a finalize with a metamethod returned; without one the weight of a
 * finalize without */
int FUN_00dc6470(HksCollector *collector, lua_State *s, HksUserdata *userdata) /* derived name */
{
    if (const u64 metatable = reinterpret_cast<u64>(userdata->metatable)) {
        lua_State *thread = collector->state;
        HksObject gc;
        if (metatable & 1)
            gc = FUN_00dc74e0(thread->global,
                              reinterpret_cast<const HksStruct *>(metatable & ~1ull), 15);
        else
            gc = getKey(reinterpret_cast<const HksTable *>(metatable),
                        thread->global->unknown208[15]);
        if (gc.type & 0xf) {
            HksObject *top = s->top;
            top[0] = gc;
            top[1].type = 7;
            top[1].value.pointer = userdata;
            s->top = top + 2;
            FUN_00d95e60(s, 1, 0);
            return collector->weights.finalizeUserdataGcMM;
        }
    }
    return collector->weights.finalizeUserdataNoMM;
}
