/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_load.h"

/* derived names: the read of a number key through a metamethod
 * (FUN_00dc8420, its body not written: it pushes the method, the object and
 * the key as a number, and reports "loop in gettable"); the fourth argument
 * is passed on untouched and the count of the steps taken goes on the
 * stack */
HksObject FUN_00dc8420(lua_State *s, HksObject object, void *unknown, HksObject method, int depth,
                       float key);

/* derived names: the metamethod of an event (1 here, the second of the
 * global's names) that an object's metatable gives: a structure's through
 * FUN_00dc74e0, a table's under the global's name of the event */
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

/* derived names: a table's (FUN_00dc8300, the metatable at +0x10) and a
 * structure's (FUN_00dc8710, at +0x20) read of a number key through the
 * metatable's method of event 1; nil without a metatable or a method. */
HksObject FUN_00dc8300(lua_State *s, HksObject object, void *unknown, int depth,
                       float key) /* derived name */
{
    HksObject result;
    result.type = 0;
    result.value.pointer = 0;
    if (const u64 metatable = reinterpret_cast<u64>(object.value.table->metatable)) {
        const HksObject method = metamethod(s, metatable, 1);
        if (method.type & 0xf)
            result = FUN_00dc8420(s, object, unknown, method, depth, key);
    }
    return result;
}

HksObject FUN_00dc8710(lua_State *s, HksObject object, void *unknown, int depth,
                       float key) /* derived name */
{
    HksObject result;
    result.type = 0;
    result.value.pointer = 0;
    if (const u64 metatable = reinterpret_cast<u64>(object.value.structure->metatable)) {
        const HksObject method = metamethod(s, metatable, 1);
        if (method.type & 0xf)
            result = FUN_00dc8420(s, object, unknown, method, depth, key);
    }
    return result;
}

/* derived name: the names of the types, from none (-1) (leaf_00dd38c0.cpp) */
extern const char *const D_16bbfa0[14];

/* hksi_lua_typename (the name from its assertion messages), inlined */
inline const char *hksi_lua_typename(lua_State *s, int tp)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xa01a276, "s != NULL", "hksi_lua_typename",
               "Parameter 's' must be a valid state pointer", HKS_VM_CORE_FILE, 1238);
        __builtin_trap();
    }
    if (!(tp >= -1 && tp < -1 + 14)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xee4233, "tp >= LUA_TNONE && tp < (LUA_TNONE + NUM_TYPE_OBJECTS)",
               "hksi_lua_typename", "Parameter 'tp' is not in the valid range", HKS_VM_CORE_FILE,
               1239);
        __builtin_trap();
    }
    return D_16bbfa0[tp + 1];
}

/* derived name: any other value's read of a number key through its
 * metatable's method of event 1: a table's, a userdata's or a structure's
 * own metatable, else the one the registry keeps for the value's type (a
 * structure's word marked by its low bit); "attempt to index a %s value"
 * without a metatable or a method */
// NONMATCHING: 762 bytes for 774, single-unit (round 1338E, 2 compiles): the registers are the base's
// (the whole type word in r13; no guard here) and the checks in FUN_00d96dd0's order give its 12, 7, 5;
// the registry's metatable as FUN_00d96dd0's switch gives the base's `or 1` and jump. Residual: here
// the error path's null metatable is threaded past the `& 1` test straight into the table's lookup;
// the base falls from the error's call into the test (`xor r14d, r14d` before it) and lays the
// table's lookup as the test's fallthrough, the structure's FUN_00dc74e0 after it; the registry
// lookup's registers differ with it. Next: the IR after JumpThreading on this unit
HksObject FUN_00dc8830(lua_State *s, HksObject object, void *unknown, int depth,
                       float key) /* derived name */
{
    const int type = object.type & 0xf;
    u64 metatable;
    if (type == 5) {
        metatable = reinterpret_cast<u64>(object.value.table->metatable);
    } else if (type == 7) {
        metatable =
            reinterpret_cast<u64>(static_cast<HksUserdata *>(object.value.pointer)->metatable);
    } else if (type == 12) {
        metatable = reinterpret_cast<u64>(object.value.structure->metatable);
    } else {
        HksGlobal *global = s->global;
        const HksObject found = getKey(global->registry.value.table, global->unknown208[type + 27]);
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
        FUN_00d9cfb0(s, "attempt to index a %s value", hksi_lua_typename(s, type));
    const HksObject method = metamethod(s, metatable, 1);
    if (!(method.type & 0xf))
        FUN_00d9cfb0(s, "attempt to index a %s value", hksi_lua_typename(s, type));
    return FUN_00dc8420(s, object, unknown, method, depth, key);
}
