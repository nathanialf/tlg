/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_load.h"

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

/* derived name: whether two metamethods are the same: their type and the
 * low word of their value (as the base compares them) */
static inline bool sameMethod(const HksObject &a, const HksObject &b)
{
    return (a.type & 0xf) == (b.type & 0xf) && a.value.boolean == b.value.boolean;
}

/* derived names: the "__lt" metamethod (event 14) of two values of one
 * type, which both must have and share (Lua's call_orderTM), else the error "operator < is not supported for <type> < <type>"
 * and nil (both words 0) */
HksObject FUN_00db75c0(lua_State *s, const HksObject *left, const HksObject *right)
{
    if ((left->type & 0xf) == (right->type & 0xf)) {
        const HksObject method = FUN_00ddc390(s, *left, 14);
        if (method.type & 0xf) {
            const HksObject other = FUN_00ddc390(s, *right, 14);
            if ((other.type & 0xf) && sameMethod(method, other))
                return method;
        }
    }
    FUN_00d9cfb0(s, "operator %s is not supported for %s %s %s", "<",
                 hksi_lua_typename(s, left->type & 0xf), "<",
                 hksi_lua_typename(s, right->type & 0xf));
    HksObject nil;
    nil.type = 0;
    nil.value.pointer = 0;
    return nil;
}
