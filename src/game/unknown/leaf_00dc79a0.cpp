/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_load.h"

/* derived names: the read of a key through a metamethod (FUN_00dc7750,
 * leaf_00dc7750.cpp); the fifth argument is passed on untouched */
HksObject FUN_00dc7750(lua_State *s, HksObject object, const HksObject *key, void *unknown,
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

/* FUN_00dc79a0: any other value's read of a key through its metatable's
 * method of event 1 (Lua's luaV_gettable's metamethod step), the key held
 * by pointer (FUN_00dc7fd0's twin): a table's, a userdata's or a
 * structure's own metatable, else the one the registry keeps for the
 * value's type (a structure's word marked by its low bit); "attempt to
 * index a %s value" without a metatable or a method. derived name */
// NONMATCHING: 818 bytes for 804, 14/214 single-unit (round 1363E, 1 compile): FUN_00dc7fd0's residual
// (leaf_00dc7cd0.cpp), the same body: the base keeps the object's whole type word in r12 to the call of
// FUN_00dc7750 and loads the guard's address again at the end; this build keeps the guard's address in r12
// and spills the type word in each branch; with it the no-metatable error is laid out after the method's
// lookup (the base falls into the error from the registry's test). Next: FUN_00dc7fd0's lead, what raises
// the type word's spill weight above the guard's in the base.
HksObject FUN_00dc79a0(lua_State *s, HksObject object, const HksObject *key, void *unknown,
                       int depth)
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
    return FUN_00dc7750(s, object, key, unknown, method, depth);
}
