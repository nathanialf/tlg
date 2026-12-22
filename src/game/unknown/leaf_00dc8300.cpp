/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_load.h"

/* derived names: the read of a number key through a metamethod
 * (vm-core.cpp: it pushes the method, the object and the key as a number,
 * and reports "loop in gettable"): the object, the key, the calling
 * instruction (vm_call's), the method and the steps left. The key stands
 * before the instruction: FUN_00dc8830 loads them for its last call in that
 * order (0xdc8a9f, 0xdc8aa4) */
HksObject FUN_00dc8420(lua_State *s, HksObject object, float key, const void *pc, HksObject method,
                       int depth);

/* derived names: the metamethod of an event (1 here, the second of the
 * global's names) that an object's metatable gives: a structure's through
 * FUN_00dc74e0, a table's under the global's name of the event */
static inline HksObject metamethod(lua_State *s, const void *metatable, int event)
{
    HksObject method;
    const u64 word = reinterpret_cast<u64>(metatable);
    if (word & 1) {
        const HksStruct *structure = reinterpret_cast<const HksStruct *>(word & ~1ull);
        method = FUN_00dc74e0(s->global, structure, event);
    } else {
        method = getKey(static_cast<const HksTable *>(metatable), s->global->unknown208[event]);
    }
    return method;
}

/* derived names: a table's (FUN_00dc8300, the metatable at +0x10) and a
 * structure's (FUN_00dc8710, at +0x20) read of a number key through the
 * metatable's method of event 1; nil without a metatable or a method. */
HksObject FUN_00dc8300(lua_State *s, HksObject object, float key, const void *pc,
                       int depth) /* derived name */
{
    HksObject result;
    result.type = 0;
    result.value.pointer = 0;
    if (const void *metatable = object.value.table->metatable) {
        const HksObject method = metamethod(s, metatable, 1);
        if (method.type & 0xf)
            result = FUN_00dc8420(s, object, key, pc, method, depth);
    }
    return result;
}

HksObject FUN_00dc8710(lua_State *s, HksObject object, float key, const void *pc,
                       int depth) /* derived name */
{
    HksObject result;
    result.type = 0;
    result.value.pointer = 0;
    if (const void *metatable = object.value.structure->metatable) {
        const HksObject method = metamethod(s, metatable, 1);
        if (method.type & 0xf)
            result = FUN_00dc8420(s, object, key, pc, method, depth);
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
HksObject FUN_00dc8830(lua_State *s, HksObject object, float key, const void *pc,
                       int depth) /* derived name */
{
    const int type = object.type & 0xf;
    const void *metatable;
    if (type == 5) {
        metatable = object.value.table->metatable;
    } else if (type == 7) {
        metatable = static_cast<HksUserdata *>(object.value.pointer)->metatable;
    } else if (type == 12) {
        metatable = object.value.structure->metatable;
    } else {
        HksGlobal *global = s->global;
        const HksObject name = global->unknown208[type + 27];
        const HksObject found = getKey(global->registry.value.table, name);
        switch (found.type & 0xf) {
        case 0:
            metatable = 0;
            break;
        case 12:
            metatable =
                reinterpret_cast<const void *>(reinterpret_cast<u64>(found.value.structure) | 1);
            break;
        default:
            metatable = found.value.table;
            break;
        }
    }
    if (!metatable)
        FUN_00d9cfb0(s, "attempt to index a %s value", hksi_lua_typename(s, type));
    const HksObject method = metamethod(s, metatable, 1);
    if (!(method.type & 0xf))
        FUN_00d9cfb0(s, "attempt to index a %s value", hksi_lua_typename(s, type));
    return FUN_00dc8420(s, object, key, pc, method, depth);
}
