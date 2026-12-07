/* Havok Script's core API (vm-core.cpp, the file its assertions name:
 * HKS_VM_CORE_FILE). */
#include "tlg_hks_gc.h"
#include "tlg_hks_load.h"
#include "tlg_hks_memory.h"
#include "tlg_hks_profiler.h"
#include "tlg_hks_string.h"
#include "tlg_hks_table.h"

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
        result = static_cast<int>(s->global->used) / 1024;
        break;
    case 4: /* LUA_GCCOUNTB */
        result = static_cast<int>(s->global->used) % 1024;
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

extern const char D_15b947e[18]; /* "hksi_lua_typename" */
extern const char D_15b9490[55]; /* the type's range */
extern const char D_15b94c7[41]; /* the type parameter's message */
extern const char D_15b942a[36]; /* "S_API_STACK_FRAMESIZE(s) >= nargs+1" */
extern const char D_15b97a1[8];  /* "vm_call" */
extern const char D_15b97a9[22]; /* "Parameters not passed" */
extern const char D_15bc7ae[28]; /* "attempt to index a %s value" */
extern const char D_15bc7ca[17]; /* "loop in settable" */

/* derived name: the names of the types, from none (-1) (leaf_00dd38c0.cpp) */
extern const char *const D_16bbfa0[14];

/* derived names: a structure's (FUN_013bf230) and a table's (FUN_00dbca50,
 * leaf_00dbca50.cpp) raw store of a value under a string key */
void FUN_013bf230(HksStruct *structure, lua_State *s, HksString *key, const HksObject *value);
void FUN_00dbca50(Table00dbca50 *table, lua_State *s, HksString *key, const HksObject *value);

/* derived name: the call of the function below the frame's top nargs values
 * (leaf_00dc7750.cpp) */
void FUN_00dd60c0(lua_State *state, s64 nargs, int nresults, const void *pc);

/* hksi_lua_typename (the name from its assertion messages), inlined */
static inline const char *hksi_lua_typename(lua_State *s, int tp)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xa01a276, D_15b8c8e, D_15b947e, D_15b8c98, HKS_VM_CORE_FILE, 1238);
        __builtin_trap();
    }
    if (!(tp >= -1 && tp < -1 + 14)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xee4233, D_15b9490, D_15b947e, D_15b94c7, HKS_VM_CORE_FILE, 1239);
        __builtin_trap();
    }
    return D_16bbfa0[tp + 1];
}

/* vm_call (the name from its assertion message), inlined: the function and
 * its arguments must be in the frame */
static inline void vm_call(lua_State *s, int nargs, int nresults, const void *pc)
{
    if (!(argumentCount(s) >= nargs + 1)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xaaabbbce, D_15b942a, D_15b97a1, D_15b97a9, HKS_VM_CORE_INL_FILE, 38);
        __builtin_trap();
    }
    FUN_00dd60c0(s, nargs, nresults, pc);
}

/* derived names: the metamethod of an event that a metatable gives: a
 * structure's (the low bit set) through FUN_00dc74e0, a table's under the
 * global's name of the event */
static inline HksObject metamethod(lua_State *s, const u64 metatable, int event)
{
    HksObject method;
    if (metatable & 1)
        method =
            FUN_00dc74e0(s->global, reinterpret_cast<const HksStruct *>(metatable & ~1ull), event);
    else
        method =
            getKey(reinterpret_cast<const HksTable *>(metatable), s->global->unknown208[event]);
    return method;
}

/* derived name (Lua's luaH_getstr): the value under a string key in a
 * table's hash part, the nil object when there is none or no hash part */
static inline const HksObject *getString(const HksTable *table, const HksString *key)
{
    const HksNode *nodes = table->nodes;
    if (nodes) {
        const u64 p = reinterpret_cast<u64>(key);
        const HksNode *node = &nodes[table->mask & (p ^ (p >> 5) ^ (p >> 8))];
        do {
            if (node->key.value.pointer == key && (node->key.type & 0xf) == 4)
                return &node->value;
            node = reinterpret_cast<HksNode *const *>(nodes)[~(node - nodes)];
        } while (node);
    }
    return &D_1557370;
}

/* derived name: the type tag of a structure's value under a string key:
 * its named slot's, else its table's, nil without a table */
static inline int structureTag(const HksStruct *structure, const HksString *key)
{
    const HksStructurePrototype *type = structure->type;
    for (size_t i = 0; i < type->slotCount; ++i) {
        if (type->slots[i].name == key) {
            const size_t index = type->slots[i].index;
            return reinterpret_cast<const u8 *>(structure->words)[index / 8 * 64 + index % 8] & 0xf;
        }
    }
    if (const HksTable *table = structure->table)
        return getString(table, key)->type & 0xf;
    return 0;
}

// NONMATCHING: 1977 bytes as the base, 15/491 single-unit (round 1399E, 2 compiles, written only): the
// type tests come out 5, 7, 12 (SelectionDAGBuilder's switch lowering, equal case weights keep the
// values' order, SelectionDAGBuilder.cpp:7930-7948) where the base tests 12, 7, 5; the order 5, 7, 12
// in the source with the userdata's arm apart is 1536 bytes (worse). Then register assignment (the
// object's word in r9 in the base, r10 here). Next: what gives the base's case weights.
/* derived names: Lua's luaV_settable for a string key: a structure's or a
 * table's store when the key is there or the metatable has no method of
 * event 2 (newindex); a function method called with the object, the key and
 * the value (no result); any other method stored into in turn, for at most
 * 32 steps ("loop in settable"); a value of another type has its metatable
 * from its own (a userdata's) or the registry's for its type, and "attempt
 * to index a %s value" without one or without a method */
void FUN_00dc9270(lua_State *s, HksObject object, HksString *key, const HksObject *value,
                  const void *pc) /* derived name */
{
    for (int depth = 32;;) {
        const int type = object.type & 0xf;
        HksObject method;
        if (type == 12) {
            HksStruct *structure = object.value.structure;
            if (structureTag(structure, key)) {
                FUN_013bf230(structure, s, key, value);
                return;
            }
            method = metamethod(s, reinterpret_cast<u64>(structure->metatable), 2);
            if (!(method.type & 0xf)) {
                FUN_013bf230(structure, s, key, value);
                return;
            }
        } else if (type == 5) {
            HksTable *table = object.value.table;
            if (getString(table, key)->type & 0xf) {
                FUN_00dbca50(reinterpret_cast<Table00dbca50 *>(table), s, key, value);
                return;
            }
            method = metamethod(s, reinterpret_cast<u64>(table->metatable), 2);
            if (!(method.type & 0xf)) {
                FUN_00dbca50(reinterpret_cast<Table00dbca50 *>(table), s, key, value);
                return;
            }
        } else {
            u64 metatable;
            if (type == 7) {
                metatable = reinterpret_cast<u64>(
                    static_cast<HksUserdata *>(object.value.pointer)->metatable);
            } else {
                HksGlobal *global = s->global;
                const HksObject found =
                    getKey(global->registry.value.table, global->unknown208[type + 27]);
                switch (found.type & 0xf) {
                case 0:
                    metatable = 0;
                    break;
                case 12:
                    metatable = reinterpret_cast<u64>(found.value.structure) | 1;
                    break;
                default:
                    metatable = reinterpret_cast<u64>(found.value.table);
                    break;
                }
            }
            if (!metatable)
                FUN_00d9cfb0(s, D_15bc7ae, hksi_lua_typename(s, type));
            method = metamethod(s, metatable, 2);
            if (!(method.type & 0xf))
                FUN_00d9cfb0(s, D_15bc7ae, hksi_lua_typename(s, type));
        }
        const int tag = method.type & 0xf;
        if (tag == 9 || tag == 10) {
            HksObject v;
            v.type = value->type;
            v.value = value->value;
            if (s->top + 4 > s->last)
                FUN_00dbb2e0(&s->callInfos, s, 4);
            HksObject *top = s->top;
            top[0].type = method.type;
            top[0].value = method.value;
            top[1].type = object.type;
            top[1].value = object.value;
            top[2].type = 4;
            top[2].value.pointer = key;
            top[3].type = v.type;
            top[3].value = v.value;
            s->top = top + 4;
            vm_call(s, 3, 0, pc);
            return;
        }
        if (depth == 0)
            FUN_00d9cfb0(s, D_15bc7ca);
        --depth;
        object = method; /* Lua: t = tm, the store repeated on the method */
        if (tag == 12 && !object.value.structure->metatable) {
            FUN_013bf230(object.value.structure, s, key, value);
            return;
        }
        if (tag == 5 && !object.value.table->metatable) {
            FUN_00dbca50(reinterpret_cast<Table00dbca50 *>(object.value.table), s, key, value);
            return;
        }
    }
}
