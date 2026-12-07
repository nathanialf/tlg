/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_load.h"

/* derived names: the read of a key held by value through a metamethod
 * (FUN_00dbbc10, its body not written: it pushes the method, the object and
 * the key); the fifth argument is passed on untouched */
HksObject FUN_00dbbc10(lua_State *s, HksObject object, HksObject key, void *unknown,
                       HksObject method, int depth);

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

/* derived names: a table's (FUN_00dc7cd0, the metatable at +0x10) and a
 * structure's (FUN_00dc7e50, at +0x20) read of a key held by value through
 * the metatable's method of event 1; nil without a metatable or a method. */
// NONMATCHING: register allocation only (same instructions but the registers): the base keeps the
// stack guard's address in r12 and reads it again after FUN_00dc74e0 (0xdc7ce1), the object's value
// moving to rbx over that call and the result's value in rbx; this build keeps the guard in rbx
// and spills the object's value. The early-return spelling is further off (round 885E).
HksObject FUN_00dc7cd0(lua_State *s, HksObject object, HksObject key, void *unknown,
                       int depth) /* derived name */
{
    HksObject result;
    result.type = 0;
    result.value.pointer = 0;
    if (const u64 metatable = reinterpret_cast<u64>(object.value.table->metatable)) {
        const HksObject method = metamethod(s, metatable, 1);
        if (method.type & 0xf)
            result = FUN_00dbbc10(s, object, key, unknown, method, depth);
    }
    return result;
}

// NONMATCHING: register allocation only (same instructions but the registers): the base keeps the
// stack guard's address in r12 and reads it again after FUN_00dc74e0 (0xdc7ce1), the object's value
// moving to rbx over that call and the result's value in rbx; this build keeps the guard in rbx
// and spills the object's value. The early-return spelling is further off (round 885E).
HksObject FUN_00dc7e50(lua_State *s, HksObject object, HksObject key, void *unknown,
                       int depth) /* derived name */
{
    HksObject result;
    result.type = 0;
    result.value.pointer = 0;
    if (const u64 metatable = reinterpret_cast<u64>(object.value.structure->metatable)) {
        const HksObject method = metamethod(s, metatable, 1);
        if (method.type & 0xf)
            result = FUN_00dbbc10(s, object, key, unknown, method, depth);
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

/* derived name: any other value's read of a key through its metatable's
 * method of event 1 (Lua's luaV_gettable's metamethod step): a table's, a
 * userdata's or a structure's own metatable (FUN_00d96dd0's order), else the one the registry
 * keeps for the value's type (a structure's word marked by its low bit);
 * "attempt to index a %s value" without a metatable or a method */
// NONMATCHING: 808 bytes for 814, single-unit (round 1338E, 3 compiles): the checks in FUN_00d96dd0's
// order give the base's 12, 7, 5, the registry's metatable as its switch (FUN_00dc8830's form); register
// allocation: the base keeps the object's
// whole type word in r12 to the call of FUN_00dbbc10 and loads the guard's address again at the end
// (as FUN_00dc7cd0's residual, the other way round); this build keeps the guard's address in r12 and
// spills the type word in each branch. Next: what raises the type word's weight in the base
HksObject FUN_00dc7fd0(lua_State *s, HksObject object, HksObject key, void *unknown,
                       int depth) /* derived name */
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
    return FUN_00dbbc10(s, object, key, unknown, method, depth);
}
