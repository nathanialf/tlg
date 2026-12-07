/* Havok Script's core API (vm-core.cpp, the file its assertions name:
 * HKS_VM_CORE_FILE). */
#include "tlg_hks_gc.h"
#include "tlg_hks_memory.h"
#include "tlg_hks_profiler.h"
#include "tlg_hks_string.h"

extern const char D_15b8c8e[10]; /* "s != NULL" */
extern const char D_15bcbdd[17]; /* "hksi_hks_setname" */
extern const char D_15b9808[48]; /* the state parameter's message */
extern const char D_15b9a33[13]; /* "name != NULL" */
extern const char D_15bcbee[34]; /* the name parameter's message */
extern const char D_15bd19b[12]; /* "hksi_lua_gc" */
extern const char D_15b8c98[44]; /* the state parameter's message */

/* derived name: the profiler told of a state's name (leaf_00dcaba0.cpp) */
void FUN_00dcb2e0(Writer00dcaee0 *writer, lua_State *state);

/* hksi_hks_setname (the name from its assertion messages): the state's name
 * set to the string of a text (the VM's table of strings, its hash
 * hashString's), barriered against the state, and the profiler told; timed
 * as an API call */
void FUN_00dd0320(lua_State *s, const char *name)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xdbc17263, D_15b8c8e, D_15bcbdd, D_15b9808, HKS_VM_CORE_FILE, 278);
        __builtin_trap();
    }
    HksApiTimer timer(s);
    if (!(name != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xdbc17264, D_15b9a33, D_15bcbdd, D_15bcbee, HKS_VM_CORE_FILE, 282);
        __builtin_trap();
    }
    const size_t length = strlen(name);
    HksString *string =
        FUN_00dd06f0(&s->global->strings, s, 0, name, length, hashString(name, length));
    s->name = string;
    HksObject value;
    value.type = 4;
    value.value.pointer = string;
    gcBarrier(s, reinterpret_cast<HksGcObject *>(s), &value);
    if (Writer00dcaee0 *profiler = s->global->profiler)
        FUN_00dcb2e0(profiler, s);
}

/* derived name: the collector's part of a state's global state */
static inline HksGcStep00dbdce0 *collectorState(lua_State *s)
{
    return reinterpret_cast<HksGcStep00dbdce0 *>(s->global);
}

/* hksi_lua_gc (the name from its assertion message), Lua's lua_gc: stop,
 * restart (the collector's thread for finalizers made when first needed),
 * a full collection, the bytes in use in kilobytes and the rest in bytes,
 * a step of the collector with the budget given (non-zero when it ended a
 * cycle), and the pause and the step multiplier set (their old values
 * returned); -1 for an option it does not know; timed as an API call */
// NONMATCHING: 1064 bytes for 1062 (round 1380E, 3 compiles; the finalizers' wrapper a GOT load single-unit,
// its `lea` in a mini with leaf_00dc6ea0.cpp): every block the base's, every case's instructions the base's.
// Left: the timer's saved second counter (spilled at [rbp-0x30]) is reloaded at the start of the restart's
// last block and before the step's mode is put back; the base reloads it last in both, after `mov r9d, ebx`
// and after the mode's store, so the two reloads are one tail (0xdd5e7f) and the mode comes back in r8d.
// Next: where SplitKit places the reload of a value live through a block that does not use it (greedy's
// region split, enterIntvAtEnd against enterIntvBefore), read on this unit's -print-after=greedy.
int FUN_00dd5b60(lua_State *s, int what, int data)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x1970abc6, D_15b8c8e, D_15bd19b, D_15b8c98, HKS_VM_CORE_FILE, 948);
        __builtin_trap();
    }
    HksApiTimer timer(s);
    int result = 0;
    switch (what) {
    case 0: /* LUA_GCSTOP */
        collectorState(s)->stopped = true;
        break;
    case 1: { /* LUA_GCRESTART */
        HksGcStep00dbdce0 *g = collectorState(s);
        g->stopped = false;
        makeFinalizerThread(reinterpret_cast<GarbageCollector00dc6590 *>(&g->collector));
        break;
    }
    case 2: { /* LUA_GCCOLLECT */
        HksGcStep00dbdce0 *g = collectorState(s);
        HksGcStep00dbdce0::Collector *collector = &g->collector;
        if (!(g->beforeCollect && g->beforeCollect(g->beforeCollectUser))) {
            const int mode = collector->mode;
            collector->mode = 0x80000000;
            FUN_00dc31a0(collector, s, 1, -1);
            collector->mode = mode;
        }
        break;
    }
    case 3: /* LUA_GCCOUNT */
        result = static_cast<int>(reinterpret_cast<HksMemory00dc6090 *>(s->global)->used) / 1024;
        break;
    case 4: /* LUA_GCCOUNTB */
        result = static_cast<int>(reinterpret_cast<HksMemory00dc6090 *>(s->global)->used) % 1024;
        break;
    case 5: { /* LUA_GCSTEP */
        HksGcStep00dbdce0 *g = collectorState(s);
        HksGcStep00dbdce0::Collector *collector = &g->collector;
        if (!(g->beforeCollect && g->beforeCollect(g->beforeCollectUser))) {
            if (data)
                g->stepBudget = g->stepFactor * data;
            collector->budget = g->stepBudget;
            const int mode = collector->mode;
            collector->mode = 1;
            result = FUN_00dc31a0(collector, s, 1, data);
            collector->mode = mode;
        }
        break;
    }
    case 6: { /* LUA_GCSETPAUSE */
        HksGcStep00dbdce0 *g = collectorState(s);
        result = g->pause;
        g->pause = data;
        break;
    }
    case 7: { /* LUA_GCSETSTEPMUL */
        HksGcStep00dbdce0 *g = collectorState(s);
        result = g->stepScale;
        int budget;
        int mode;
        if (data > 0) {
            g->stepScale = data;
            budget = g->stepFactor * data;
            mode = 1;
        } else {
            g->stepScale = 1;
            budget = g->stepFactor;
            mode = 0x80000000;
        }
        g->stepBudget = budget;
        g->collector.budget = budget;
        g->collector.mode = mode;
        break;
    }
    default:
        result = -1;
    }
    return result;
}
