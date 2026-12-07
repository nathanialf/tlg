/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_load.h"
#include "tlg_hks_profiler.h"

/* derived names: the protected call (vm-core.cpp) and the profiler told
 * of a return to a state at a depth (leaf_00dcb1e0.cpp) */
int FUN_013bd2d0(lua_State *s, void (*function)(lua_State *, s64, int, const void *), s64 nargs,
                 int nresults);
void FUN_00dcb1e0(Writer00dcaee0 *writer, u64 first, u32 second);

/* derived names: a function run in protected mode with its argument (Lua's
 * luaD_pcall, FUN_00d95600's protected part without a handler): its one
 * result left at the top the call started from, the base put back; on an
 * error also the yield count, the open upvalues above that top closed, the
 * call record and the debugger's stop put back, and the profiler told;
 * the status returned, 0 when nothing was raised */
// NONMATCHING: 582 bytes for 592, 30/157 single-unit (round 1511E, 3 compiles): blocks, calls, the upvalues'
// loop and the barrier are the base's. Left: the saved offsets' forms (the base makes the level and the
// error path's base as `shl 0x1c; sar 0x1c` and the result's slot as `shr 4; movsxd; shl 4`, the success
// path the reverse; this build the other way round each), with the frame and top in r15 and r12 swapped.
int FUN_00d9d220(lua_State *s, void (*function)(lua_State *, s64, int, const void *),
                 s64 argument) /* derived name */
{
    const int base = s->base - s->stack;
    const int top = s->top - s->stack;
    const int depth = callDepth(s);
    const int yieldCount = s->unknown98;
    const bool debugging = s->debugging;
    const int status = FUN_013bd2d0(s, function, argument, 1);
    if (status != 0) {
        s->unknown98 = yieldCount;
        HksObject *level = s->stack + top;
        HksUpvalue *previous = s->openUpvalues;
        for (HksUpvalue *upvalue = previous; upvalue; upvalue = upvalue->next) {
            if (upvalue->value < level) {
                previous = upvalue;
                continue;
            }
            NewUpvalue00df0050::Body &body = reinterpret_cast<NewUpvalue00df0050 *>(upvalue)->body;
            body.closed = *body.value;
            body.value = &body.closed;
            gcBarrier(s, reinterpret_cast<HksGcObject *>(upvalue), &body.closed);
            if (upvalue == s->openUpvalues) {
                s->openUpvalues = s->openUpvalues->next;
                previous = s->openUpvalues;
            } else {
                previous->next = upvalue->next;
            }
        }
        s->callInfo = s->callInfos + depth;
        HksObject *message = s->top - 1;
        s->base = s->stack + base;
        s->top = s->stack + top;
        *s->top = *message;
        ++s->top;
        if (!debugging && s->debugging) {
            s->unknown38 = 0;
            s->unknown40 = -2;
            s->debugging = false;
        }
        if (Writer00dcaee0 *profiler = s->global->profiler)
            FUN_00dcb1e0(profiler, reinterpret_cast<u64>(s), depth);
        return status;
    }
    HksObject *result = s->stack + top;
    *result = s->top[-1];
    s->base = s->stack + base;
    s->top = result + 1;
    return 0;
}
