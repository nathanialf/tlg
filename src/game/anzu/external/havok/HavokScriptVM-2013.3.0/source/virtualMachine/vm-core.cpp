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

extern const char D_15bea8d[99];  /* the assertion's format */
extern const char D_15b9abf[16];  /* "lua_pushfstring" */
extern const char D_15b906b[102]; /* this file's name, as its assertions pass it */

/* hksi_lua_pushvfstring (the name from its assertion message, FUN_00dd44b0,
 * its body not written) */
const char *FUN_00dd44b0(lua_State *s, const char *format, va_list arguments);

/* lua_pushfstring (the name from its assertion message): the text formatted
 * and pushed (hksi_lua_pushvfstring); timed as an API call. The public
 * entry beside hksi_lua_pushfstring (FUN_00d96630), the same body. */
const char *FUN_00d97520(lua_State *s, const char *format, ...)
{
    if (!(s != 0)) {
        printf(D_15bea8d, 0x1a01a376, D_15b8c8e, D_15b9abf, D_15b8c98, D_15b906b, 1188);
        __builtin_trap();
    }
    HksApiTimer timer(s);
    va_list arguments;
    va_start(arguments, format);
    const char *text = FUN_00dd44b0(s, format, arguments);
    va_end(arguments);
    return text;
}

/* hksi_lua_gc (the name from its assertion message), Lua's lua_gc: stop,
 * restart (the collector's thread for finalizers made when first needed),
 * a full collection, the bytes in use in kilobytes and the rest in bytes,
 * a step of the collector with the budget given (non-zero when it ended a
 * cycle), and the pause and the step multiplier set (their old values
 * returned); -1 for an option it does not know; timed as an API call */
// NONMATCHING: 1064 bytes for 1062, 72/239 single-unit and in a mini with leaf_00dc6ea0.cpp (round 1380E, 3 compiles; 1431E; the finalizers' wrapper a GOT load single-unit,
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
        s->global->collector.stopped = true;
        break;
    case 1: { /* LUA_GCRESTART */
        HksCollector *collector = &s->global->collector;
        collector->stopped = false;
        makeFinalizerThread(collector);
        break;
    }
    case 2: { /* LUA_GCCOLLECT */
        HksCollector *collector = &s->global->collector;
        if (!(collector->beforeCollect && collector->beforeCollect(collector->state))) {
            const int floor = collector->floor;
            collector->floor = 0x80000000;
            FUN_00dc31a0(collector, s, 1, -1);
            collector->floor = floor;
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
        HksCollector *collector = &s->global->collector;
        if (!(collector->beforeCollect && collector->beforeCollect(collector->state))) {
            if (data)
                collector->stepBudget = collector->stepFactor * data;
            collector->remaining = collector->stepBudget;
            const int floor = collector->floor;
            collector->floor = 1;
            result = FUN_00dc31a0(collector, s, 1, data);
            collector->floor = floor;
        }
        break;
    }
    case 6: { /* LUA_GCSETPAUSE */
        HksCollector *collector = &s->global->collector;
        result = collector->pause;
        collector->pause = data;
        break;
    }
    case 7: { /* LUA_GCSETSTEPMUL */
        HksCollector *collector = &s->global->collector;
        result = collector->stepScale;
        int budget;
        int mode;
        if (data > 0) {
            collector->stepScale = data;
            budget = collector->stepFactor * data;
            mode = 1;
        } else {
            collector->stepScale = 1;
            budget = collector->stepFactor;
            mode = 0x80000000;
        }
        collector->stepBudget = budget;
        collector->remaining = budget;
        collector->floor = mode;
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

/* derived name: the names of the types, from none (-1) (leaf_00dd38c0.cpp);
 * generated from the base by tools/gen_data_inc.py, docs/DECISIONS.md D18.
 * Defined here: the unit of FUN_0047dea0 (config/homes.base.txt), the
 * lowest function that reads it */
extern const char *const D_16bbfa0[14];
const char *const D_16bbfa0[14] = {
#include "gen/D_16bbfa0.inc"
};

/* derived names: a structure's (FUN_013bf230) and a table's (FUN_00dbca50,
 * leaf_00dbca50.cpp) raw store of a value under a string key */
void FUN_013bf230(HksStruct *structure, lua_State *s, HksString *key, const HksObject *value);
void FUN_00dbca50(HksTable *table, lua_State *s, HksString *key, const HksObject *value);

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
            return reinterpret_cast<const u8 *>(structure->words)[(index >> 3 << 6) + (index & 7)] &
                   0xf;
        }
    }
    if (const HksTable *table = structure->table)
        return getString(table, key)->type & 0xf;
    return 0;
}

// NONMATCHING: 1961 bytes for 1977, 19/487 single-unit (351 of 484 by an aligned diff; round 1469E): the
// type tests 12, 7, 5 as the base (the table's arm written first, and the loop end's table test before the
// structure's, cookbook 36860) and the slot byte's index the base's `(i << 3) & 0x7c0` (a shift, not a
// division: InstCombine narrows `udiv (zext i8)` to i8, visitUDiv). Left: register assignment (the
// object's type stays in esi and is spilled at the loop top in the base, copied to r11d here; its word in
// r9, r10 here) and the blocks after the metatable lookups (the base shares one `test byte [rcx], 0xf`
// tail per arm; here two pointer loads), 16 bytes.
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
        if (type == 5) {
            HksTable *table = object.value.table;
            if (getString(table, key)->type & 0xf) {
                FUN_00dbca50(table, s, key, value);
                return;
            }
            method = metamethod(s, reinterpret_cast<u64>(table->metatable), 2);
            if (!(method.type & 0xf)) {
                FUN_00dbca50(table, s, key, value);
                return;
            }
        } else if (type == 12) {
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
        if (tag == 5 && !object.value.table->metatable) {
            FUN_00dbca50(object.value.table, s, key, value);
            return;
        }
        if (tag == 12 && !object.value.structure->metatable) {
            FUN_013bf230(object.value.structure, s, key, value);
            return;
        }
    }
}

extern const char D_15bbe24[99]; /* the error for no backing table, a number key */

/* derived name: a table's raw store of a value under a number key
 * (its body not written) */
void FUN_00dbd3b0(HksTable *table, lua_State *s, const HksObject *value, float key);

/* derived name (Lua's luaH_getnum): a copy of the value under a number key
 * in a table, its array part's slot when the key is an index into it, else
 * its hash part's, the nil object when there is none; by value in getKey's
 * form (tlg_hks.h): the base forms the found value's two addresses, word
 * first for the nil object (0xdc8532 `lea rbx, D+8; lea rax, D`) */
static inline HksObject getNumber(const HksTable *table, float key)
{
    const HksObject *array = table->array;
    if (array) {
        const int index = static_cast<int>(key);
        if (static_cast<float>(index) == key && static_cast<u32>(index - 1) < table->arraySize)
            return array[static_cast<u32>(index - 1)];
    }
    const HksNode *nodes = table->nodes;
    if (nodes) {
        const HksNode *node = &nodes[static_cast<u32>(static_cast<int>(key) & table->mask)];
        do {
            if ((node->key.type & 0xf) == 3 && node->key.value.number == key)
                return node->value;
            node = reinterpret_cast<HksNode *const *>(nodes)[~(node - nodes)];
        } while (node);
    }
    return D_1557370;
}

/* derived name: a structure's value under a number key: its table's
 * (getNumber), the nil object without a table */
static inline HksObject structureNumber(const HksStruct *structure, float key)
{
    const HksTable *table = structure->table;
    if (table)
        return getNumber(table, key);
    return D_1557370;
}

/* derived name: a structure's backing table, made when it has none (an
 * error when its type allows none) */
static inline HksTable *backingTable(lua_State *s, HksStruct *structure, float key)
{
    HksTable *table = structure->table;
    if (!table) {
        const HksStructurePrototype *type = structure->type;
        if (!type->allowsBackingTable)
            FUN_00d9cfb0(s, D_15bbe24, key, type->name->data);
        table = newTable(s);
        structure->table = table;
        HksObject object;
        object.value.table = table;
        object.type = 5;
        gcBarrier(s, reinterpret_cast<HksGcObject *>(structure), &object);
    }
    return table;
}

extern const char D_15bbfea[17]; /* "loop in gettable" */

/* derived names: a table's (FUN_00dc8300), a structure's (FUN_00dc8710)
 * and any other value's (FUN_00dc8830) read of a number key through its
 * metatable's method of event 1 (index; leaf_00dc8300.cpp) */
HksObject FUN_00dc8300(lua_State *s, HksObject object, void *unknown, int depth, float key);
HksObject FUN_00dc8710(lua_State *s, HksObject object, void *unknown, int depth, float key);
HksObject FUN_00dc8830(lua_State *s, HksObject object, void *unknown, int depth, float key);

/* derived names: Lua's luaV_gettable's step for a number key through the
 * method of event 1 (index) the object's metatable gave: a function method
 * called with the object and the key (one result, popped); else, the depth
 * left counted down ("loop in gettable" at 0), a structure's backing table's
 * or a table's value under the key, or the method's own metatable's method
 * when there is none; any other method read through its metatable */
HksObject FUN_00dc8420(lua_State *s, HksObject object, void *unknown, HksObject method, int depth,
                       float key)
{
    const int tag = method.type & 0xf;
    if (tag == 9 || tag == 10) {
        if (s->top + 3 > s->last)
            FUN_00dbb2e0(&s->callInfos, s, 3);
        HksObject *top = s->top;
        top[0].type = method.type;
        top[0].value = method.value;
        top[1].type = object.type;
        top[1].value = object.value;
        top[2].type = 3;
        top[2].value.number = key;
        s->top = top + 3;
        vm_call(s, 2, 1, unknown);
        const HksObject result = s->top[-1];
        --s->top;
        return result;
    }
    if (depth == 0)
        FUN_00d9cfb0(s, D_15bbfea);
    --depth;
    if (tag == 5) {
        const HksObject value = getNumber(method.value.table, key);
        if (value.type & 0xf)
            return value;
        return FUN_00dc8300(s, method, unknown, depth, key);
    }
    if (tag == 12) {
        const HksObject value = structureNumber(method.value.structure, key);
        if (value.type & 0xf)
            return value;
        return FUN_00dc8710(s, method, unknown, depth, key);
    }
    return FUN_00dc8830(s, method, unknown, depth, key);
}

// NONMATCHING: 2949 bytes for 2951, 35/732 single-unit (400 of 720 by an aligned diff; round 1431E, 2
// compiles, written only): every block and string the base's, the dispatch 12, 7, 5 (the table's arm written
// first, cookbook 36860). Left: the base keeps the self call (`jmp 0xdc9a30` with the depth less one) and
// tail-calls FUN_00dbd3b0 after each backing table's creation (one shared `jmp`); here the link stage makes
// the recursion a loop and the three calls after the creation stay calls (TailCallElim's markTails: the
// blocks and the barrier's object escape before them; at stage 1 (-O2 -S of the unit) the self call is
// kept and these three are not `tail`). Next: what keeps those three `tail` in the base though the escapes
// precede them (a call marked tail before the escapes were inlined keeps its mark: InlineFunction.cpp:1124).
/* derived names: Lua's luaV_settable for a number key (FUN_00dc9270's for a
 * string): a structure's backing table's or a table's store when the key is
 * there or the metatable has no method of event 2 (newindex); a function
 * method called with the object, the key and the value (no result); any
 * other method stored into in turn, the depth left counted down ("loop in
 * settable" at 0); a value of another type has its metatable from its own
 * (a userdata's) or the registry's for its type, and "attempt to index a %s
 * value" without one or without a method */
void FUN_00dc9a30(lua_State *s, HksObject object, float key, const HksObject *value, const void *pc,
                  int depth) /* derived name */
{
    const int type = object.type & 0xf;
    HksObject method;
    if (type == 5) {
        HksTable *table = object.value.table;
        if (getNumber(table, key).type & 0xf) {
            FUN_00dbd3b0(table, s, value, key);
            return;
        }
        method = metamethod(s, reinterpret_cast<u64>(table->metatable), 2);
        if (!(method.type & 0xf)) {
            FUN_00dbd3b0(table, s, value, key);
            return;
        }
    } else if (type == 12) {
        HksStruct *structure = object.value.structure;
        if (structureNumber(structure, key).type & 0xf) {
            FUN_00dbd3b0(backingTable(s, structure, key), s, value, key);
            return;
        }
        method = metamethod(s, reinterpret_cast<u64>(structure->metatable), 2);
        if (!(method.type & 0xf)) {
            FUN_00dbd3b0(backingTable(s, structure, key), s, value, key);
            return;
        }
    } else {
        u64 metatable;
        if (type == 7) {
            metatable =
                reinterpret_cast<u64>(static_cast<HksUserdata *>(object.value.pointer)->metatable);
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
        top[2].type = 3;
        top[2].value.number = key;
        top[3].type = v.type;
        top[3].value = v.value;
        s->top = top + 4;
        vm_call(s, 3, 0, pc);
        return;
    }
    if (depth == 0)
        FUN_00d9cfb0(s, D_15bc7ca);
    if (tag == 12 && !method.value.structure->metatable) {
        FUN_00dbd3b0(backingTable(s, method.value.structure, key), s, value, key);
        return;
    }
    if (tag == 5 && !method.value.table->metatable) {
        FUN_00dbd3b0(method.value.table, s, value, key);
        return;
    }
    FUN_00dc9a30(s, method, key, value, pc, depth - 1);
}

extern const char D_15bbe87[58];  /* the C stack's overflow message */
extern const char D_15bd2c2[27];  /* "Attempt to call a %s value" */
extern const char D_15bd347[31];  /* "s->m_callStack.isCurrentLua(s)" */
extern const char D_15bd33d[10];  /* "vm_resume" */
extern const char D_15bd366[63];  /* the coroutine's message */
extern const char D_15bbf3d[57];  /* the C function's results' bound */
extern const char D_15bbf2f[14];  /* "callCFunction" */
extern const char D_15bbf76[49];  /* the too-few-values message */
extern const char D_15bbec1[110]; /* utils.h's path */
extern const char D_15bd271[24];  /* "numObjectsReturned >= 0" */
extern const char D_15bd289[57];  /* the results' count message */

/* derived names: a call made with the function's object to call when it
 * is not one (its __call metamethod; leaf_00dbb9f0.cpp), the call stack's
 * growth by one record (leaf_00dbb560.cpp), the table of the varargs
 * (FUN_00dbb020), the profiler told of a script function's call (its body
 * not written) and of a C function's (leaf_00dca840.cpp), and the VM's
 * three loops (by the global's choice at +0x1c0), each running the
 * function at the state's running record from an instruction until it
 * returns or yields */
HksObject *FUN_00dbb9f0(lua_State *s, HksObject *function, HksObject *top);
struct Array00dbb560;
void FUN_00dbb560(Array00dbb560 *array, lua_State *state);
void FUN_00dbb020(HksCallInfo **callInfos, lua_State *s, HksObject *arg, const HksObject *values);
void FUN_00dcad50(Writer00dcaee0 *writer, lua_State *s, HksClosure *closure);
struct CClosure00dca9c0;
void FUN_00dca840(Writer00dcaee0 *writer, lua_State *s, CClosure00dca9c0 *function);
int FUN_0149ada0(lua_State *s, const u32 *pc, int depth);
int FUN_014a29e0(lua_State *s, const u32 *pc, int depth);
int FUN_014a8fa0(lua_State *s, const u32 *pc, int depth);

/* derived name: a script function's instructions (stored unaligned) */
static inline const u32 *closureCode(const HksClosure *closure)
{
    const u32 *code;
    memcpy(&code, closure->code, sizeof code);
    return code;
}

/* derived name: what a coroutine's yield returns (lua_yield's result) */
static const int HKS_YIELD = -234837;

/* derived name: a record of the profiler's of a tag, a buffer that came
 * out full handed to FUN_00dca5c0 */
static inline void profile(lua_State *s, unsigned tag)
{
    if (Writer00dcaee0 *writer = s->global->profiler) {
        FUN_013bcc20(writer, tag);
        if (writer->buffer->full)
            FUN_00dca5c0(writer, 0);
    }
}

/* derived name: a new call's record pushed (the stack of records grown
 * when full): the caller's base kept, no tail call, no varargs, all
 * results wanted */
static inline void pushCallInfo(lua_State *s)
{
    if (s->callInfo + 1 == s->callInfoLimit)
        FUN_00dbb560(reinterpret_cast<Array00dbb560 *>(&s->callInfos), s);
    HksCallInfo *ci = ++s->callInfo;
    ci->base = s->base;
    ci->tailcalls = 0;
    ci->unknown12 = 0;
    ci->wantedResults = -1;
    ci->savedPc = 0;
}

/* derived name: the n values from a reversed in place */
static inline void reverse(HksObject *a, int n)
{
    for (int i = 0; i < n / 2; ++i) {
        const HksObject t = a[i];
        a[i] = a[n - 1 - i];
        a[n - 1 - i] = t;
    }
}

/* derived name: a call's n results moved to res, as many as the caller
 * wants (nil for those missing), the caller's base, top and record put
 * back */
static inline void returnValues(lua_State *s, HksObject *res, int n)
{
    HksCallInfo *ci = s->callInfo;
    const unsigned wanted = ci->wantedResults;
    const unsigned count = static_cast<unsigned>(n) < wanted ? n : wanted;
    const HksObject *from = s->top - n;
    for (unsigned i = 0; i < count; ++i)
        res[i] = from[i];
    HksObject *top = res + count;
    if (wanted != static_cast<unsigned>(-1)) {
        HksObject *end = res + wanted;
        for (; top < end; ++top)
            top->type = 0;
    }
    s->base = ci->base;
    s->top = top;
    s->callInfo = ci - 1;
}

/* callCFunction (the name from its assertion message, utils.h line 138),
 * inlined: a C function called, timed as an API call; unless its flag says
 * otherwise its own time counted apart (the API counter cleared through
 * the call, the second counter lowered) */
static inline int callCFunction(lua_State *s, HksCClosure *closure)
{
    const s64 counter = s->global->apiCounter;
    HksApiTimer timer(s);
    int (*function)(lua_State *) = closure->function;
    if (s->unknown98++ >= 128)
        FUN_00d9cfb0(s, D_15bbe87, 128);
    if (!(closure->flags & 1)) {
        HksGlobal *global = s->global;
        global->apiCounter = 0;
        --global->apiCounter2;
        const u64 now = hksReadTimeStampCounter();
        global->apiCycles += now - global->apiLastCycle;
        ++global->apiCalls;
        global->apiLastCycle = now;
    }
    const int numReturns = function(s);
    if (!(closure->flags & 1)) {
        HksGlobal *global = s->global;
        const u64 now = hksReadTimeStampCounter();
        global->apiCycles2 += now - global->apiLastCycle;
        ++global->apiCalls2;
        global->apiLastCycle = now;
        global->apiCounter = counter - 1;
        ++global->apiCounter2;
    }
    if (!(numReturns < 0 || numReturns <= argumentCount(s))) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xdbc71810, D_15bbf3d, D_15bbf2f, D_15bbf76, D_15bbec1, 138);
        __builtin_trap();
    }
    --s->unknown98;
    return numReturns;
}

/* vm_resume (the name from its assertion messages): a coroutine run. A
 * new one (status 1) calls the function below its nargs arguments (its
 * __call metamethod's for another value): a C function is called at once,
 * its results returned; a script function gets its frame (its varargs
 * rotated below it as a call's) and runs from its first instruction. A
 * yielded one gets the values passed to it as its yield's results and runs
 * on from the instruction it left. Running is status 2, a yield leaves 3,
 * a return 1 */
// NONMATCHING: 3196 bytes for 3078, 309 of 757 instructions in an aligned diff (round 1437E, 2 compiles,
// written only). Every block, call and assertion of the base is here (the precall of a script function
// with dbb6b0's three reversals, callCFunction's timer and its pause, the three VM loops, the postcalls).
// Left, first: the base tests the type 9, then 10, before the __call lookup and again after it (the
// chain threaded into both); this build folds `type != 9 && type != 10` into one range test
// (`add -9; cmp 2`), the chain shared, and the blocks laid out in another order from there (the same
// with the two tests in inline helpers). Next: where the fold happens (-print-after-all on this unit:
// InstCombine's or-of-icmps or SimplifyCFG's FoldBranchToCommonDest) and what source keeps it apart.
void FUN_00dd7f90(lua_State *s, s64 nargs)
{
    const int status = s->status;
    s->status = 2;
    const u32 *pc;
    if (status == 1) {
        HksObject *top = s->top;
        HksObject *func = top - (nargs + 1);
        int type = func->type & 0xf;
        if (type != 9 && type != 10) {
            const ptrdiff_t offset = func - s->stack;
            s->top = FUN_00dbb9f0(s, func, top);
            func = s->stack + offset;
            type = func->type & 0xf;
        }
        if (type == 9) {
            HksClosure *closure = static_cast<HksClosure *>(func->value.pointer);
            pc = closureCode(closure);
            if (Writer00dcaee0 *writer = s->global->profiler)
                FUN_00dcad50(writer, s, closure);
            top = s->top;
            pushCallInfo(s);
            closure = static_cast<HksClosure *>(func->value.pointer);
            const int maxStack = closure->maxStack;
            const int numParams = closure->numParams;
            if (top + maxStack + 1 > s->last) {
                const ptrdiff_t funcOffset =
                    reinterpret_cast<char *>(func) - reinterpret_cast<char *>(s->stack);
                const ptrdiff_t topOffset =
                    reinterpret_cast<char *>(top) - reinterpret_cast<char *>(s->stack);
                FUN_00dbb2e0(&s->callInfos, s, top + maxStack + 1 - s->top);
                func =
                    reinterpret_cast<HksObject *>(reinterpret_cast<char *>(s->stack) + funcOffset);
                top = reinterpret_cast<HksObject *>(reinterpret_cast<char *>(s->stack) + topOffset);
            }
            HksObject *base = func + 1;
            if (closure->flags & 2) {
                int extra = top - (base + numParams);
                if (extra < 0)
                    extra = 0;
                if (extra > 0) {
                    const int count = top - func;
                    s->callInfo->unknown12 = extra;
                    reverse(func, count - extra);
                    reverse(func + (count - extra), extra);
                    reverse(func, count);
                    base += extra;
                }
                if (closure->flags & 4)
                    FUN_00dbb020(&s->callInfos, s, base + numParams, func);
                else
                    base[numParams].type = 0;
            }
            s->base = base;
            for (; top < base + numParams; ++top)
                top->type = 0;
            s->top = base + maxStack;
        } else if (type == 10) {
            HksCClosure *closure = static_cast<HksCClosure *>(func->value.pointer);
            pushCallInfo(s);
            s->base = func + 1;
            s->top = top;
            if (s->last - s->top < 20)
                FUN_00dbb2e0(&s->callInfos, s, 20);
            if (Writer00dcaee0 *writer = s->global->profiler)
                FUN_00dca840(writer, s, reinterpret_cast<CClosure00dca9c0 *>(closure));
            const int n = callCFunction(s, closure);
            if (n == HKS_YIELD) {
                s->status = 3;
                profile(s, 7);
                return;
            }
            profile(s, 1);
            if (!(n >= 0)) {
                printf(
                    "Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
                    "%s() : \"%s\"\n\tat %s(%d)\n",
                    0xebc17521, D_15bd271, D_15bd33d, D_15bd289, HKS_VM_CORE_FILE, 1596);
                __builtin_trap();
            }
            returnValues(s, s->base - 1, n);
            s->status = 1;
            return;
        } else {
            FUN_00d9cfb0(s, D_15bd2c2, hksi_lua_typename(s, type));
            return;
        }
    } else {
        HksCallInfo *ci = s->callInfo;
        const HksObject *from = s->base;
        const unsigned n = s->top - s->base;
        const unsigned wanted = ci->wantedResults;
        const unsigned count = n < wanted ? n : wanted;
        HksObject *res = s->base - ci->unknown12 - 1;
        for (unsigned i = 0; i < count; ++i)
            res[i] = from[i];
        HksObject *top = res + count;
        if (wanted != static_cast<unsigned>(-1)) {
            const HksClosure *caller = static_cast<const HksClosure *>(ci->base[-1].value.pointer);
            HksObject *end = ci->base + ci->unknown12 + caller->maxStack;
            for (; top < end; ++top)
                top->type = 0;
        }
        pc = ci->savedPc;
        s->base = ci->base;
        s->top = top;
        s->callInfo = ci - 1;
        if (Writer00dcaee0 *writer = s->global->profiler) {
            writer->state = s;
            FUN_013bcc20(writer, 6);
            writer->buffer->write(reinterpret_cast<u64>(s));
            if (writer->buffer->full)
                FUN_00dca5c0(writer, 0);
        }
    }

    if (!((s->base[-1].type & 0xf) == 9)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xdbcdbc71, D_15bd347, D_15bd33d, D_15bd366, HKS_VM_CORE_FILE, 1638);
        __builtin_trap();
    }
    const int depth = callDepth(s);
    int n;
    switch (s->global->vmLoop) {
    case 0:
        n = FUN_0149ada0(s, pc, depth);
        break;
    case 1:
        n = FUN_014a29e0(s, pc, depth);
        break;
    case 2:
        n = FUN_014a8fa0(s, pc, depth);
        break;
    default:
        n = 0;
    }
    if (n == HKS_YIELD) {
        s->status = 3;
        profile(s, 7);
        return;
    }
    returnValues(s, s->base - s->callInfo->unknown12 - 1, n);
    profile(s, 3);
    s->status = 1;
}

extern const char D_15b941b[15]; /* "hksi_lua_pcall" */
extern const char D_15b944e[46]; /* the arguments' message */

/* derived names: the protected call of a function of the stack (FUN_013bd2d0,
 * its body not written: its status, 0 when nothing was raised) and the
 * profiler told of a return to a state at a depth (leaf_00dcb1e0.cpp) */
int FUN_013bd2d0(lua_State *s, void (*function)(lua_State *, s64, int, const void *), s64 nargs,
                 int nresults);
void FUN_00dcb1e0(Writer00dcaee0 *writer, u64 first, u32 second);

/* hksi_lua_pcall (the name from its assertion messages), Lua's lua_pcall:
 * the function below the top nargs values called in protected mode; on an
 * error the handler at errfunc (0 for none) is called on the message in
 * protected mode too (-300 when it fails or is not a function), the yield
 * count, the open upvalues above the function, the call record, the frame
 * and the debugger's stop put back, the message left in the function's
 * place and the profiler told; timed as an API call */
// NONMATCHING: 1275 bytes for 1274, 156 of 305 by an aligned diff single-unit (rounds 1474E and 1479E,
// 5 compiles): every block the base's, the unlinked upvalue's next now loaded in each arm as the base
// does (the head's arm reads it through s->openUpvalues). Left: the frame is 0x58 (base 0x68, one more
// spill pair) and the state sits in r14 (base r13), so registers differ throughout; the handler's
// status a `cmove` of the old status (base `cmovne` of -300; the not-a-function arm written first
// does not move it); the protected call's function a GOT load single-unit (FUN_00dd60c0 not defined
// in the unit).
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc)
{
    if (!(s != 0)) {
        printf(D_15bea8d, 0x990abc6, D_15b8c8e, D_15b941b, D_15b8c98, D_15b906b, 835);
        __builtin_trap();
    }
    HksApiTimer timer(s);
    if (!(argumentCount(s) >= nargs + 1)) {
        printf(D_15bea8d, 0xab091106, D_15b942a, D_15b941b, D_15b944e, D_15b906b, 841);
        __builtin_trap();
    }
    const int yieldCount = s->unknown98;
    const int depth = callDepth(s);
    const int top = s->top - s->stack;
    const int base = s->base - s->stack;
    const bool debugging = s->debugging;
    int status = FUN_013bd2d0(s, FUN_00dd60c0, nargs, nresults);
    if (status != 0) {
        if (errfunc != 0) {
            HksObject *handler = &s->stack[(errfunc < 0 ? top : base - 1) + errfunc];
            const int type = handler->type & 0xf;
            if (type == 9 || type == 10) {
                HksObject *pushed = s->top;
                *pushed = *handler;
                s->top = pushed + 1;
                hksi_lua_insert(s, -2);
                if (FUN_013bd2d0(s, FUN_00dd60c0, 1, 1) != 0)
                    status = -300;
            } else {
                status = -300;
            }
        }
        s->unknown98 = yieldCount;
        HksObject *level = s->stack + top - nargs;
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
        HksObject *function = s->stack + top - (nargs + 1);
        s->callInfo = s->callInfos + depth;
        HksObject *message = s->top - 1;
        s->base = s->stack + base;
        s->top = function;
        *function = *message;
        s->top = function + 1;
        if (!debugging && s->debugging) {
            s->unknown38 = 0;
            s->unknown40 = -2;
            s->debugging = false;
        }
        if (Writer00dcaee0 *profiler = s->global->profiler)
            FUN_00dcb1e0(profiler, reinterpret_cast<u64>(s), callDepth(s));
    }
    return status;
}

/* derived names: the debugger told of an error thrown (leaf_00d92440.cpp),
 * lua_call (leaf_00d95e60.cpp) and the panic (leaf_00ddb8c0.cpp) */
void FUN_00d92440(HksDebugger *debugger, lua_State *s, int code, const char *message);
void FUN_00d95e60(lua_State *s, int nargs, int nresults);
int FUN_00ddb8c0(lua_State *s);

/* hksi_hks_error (the name from its assertion messages): the error on the
 * stack's top raised with its code, timed as an API call. A debugger is
 * told of it first, with the message as a string (a value with a
 * __tostring metamethod given through it). Then the collector's stored
 * value is dropped unless the collector has its own jump, the timer's mark
 * set to -500 (the timer's end skipped), and the thread's error jump taken;
 * without one, the global's hook and the panic are called, and the call
 * returns. It returns nothing: the base sets no return register on either
 * exit (0xdb3f17 to the epilogue after the panic; the timer's path leaves
 * rdtsc's eax) */
void FUN_00db3c80(lua_State *s, int code)
{
    if (!(s != 0)) {
        hksAssertFailed(0xf201a886, "s != NULL", "hksi_hks_error",
                        "Parameter 's' must be a valid state pointer", HKS_VM_CORE_FILE, 1438);
    }
    HksApiTimer timer(s);
    if (!(hksi_lua_type(s, -1) != -1)) {
        hksAssertFailed(0xdbc13712, "hksi_lua_type(s, -1) != LUA_TNONE", "hksi_hks_error",
                        "No error message on the stack when calling lua_error()", HKS_VM_CORE_FILE,
                        1443);
    }
    jmp_buf *errorJump = s->errorJump;
    if (HksDebugger *debugger = s->global->debugger) {
        hksi_lua_checkstack(s, 3);
        const HksObject *message = s->top - 1;
        if (message < s->base || ((message->type & 0xf) != 3 && (message->type & 0xf) != 4)) {
            if (hksi_lua_getmetatable(s, -1)) {
                pushString(s, "__tostring");
                hksi_lua_rawget(s, -2);
                const HksObject *method = s->top - 1;
                if (method >= s->base && (method->type & 0xf) == 0) {
                    hksi_lua_pop(s, 1);
                    FUN_00d92440(debugger, s, code, toLString(s, -1, 0));
                } else {
                    lua_remove(s, -2);
                    hksi_lua_pushvalue(s, -2);
                    FUN_00d95e60(s, 1, 1);
                    FUN_00d92440(debugger, s, code, toLString(s, -1, 0));
                    hksi_lua_pop(s, 1);
                }
            } else {
                FUN_00d92440(debugger, s, code, toLString(s, -1, 0));
            }
        } else {
            FUN_00d92440(debugger, s, code, toLString(s, -1, 0));
        }
    }
    if (!s->global->collector.errorJump)
        s->global->collector.storedValue.type = 0;
    s->apiTimerMark = -500;
    if (errorJump)
        longjmp(*errorJump, code);
    if (s->global->errorHook)
        s->global->errorHook(s);
    FUN_00ddb8c0(s);
}
