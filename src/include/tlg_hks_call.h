/* Havok Script's calls and metatables as vm-core.cpp and the table's unit
 * (leaf_00dbca50.cpp) use them: the types' names, vm_call and a
 * metatable's method (moved here from vm-core.cpp). The assertions' texts
 * are the VM's, by address */
#ifndef TLG_HKS_CALL_H
#define TLG_HKS_CALL_H

#include "tlg_hks.h"
#include "tlg_libc.h"

extern const char D_15b8c8e[10]; /* "s != NULL" */
extern const char D_15b8c98[44]; /* the state parameter's message */
extern const char D_15b947e[18]; /* "hksi_lua_typename" */
extern const char D_15b9490[55]; /* the type's range */
extern const char D_15b94c7[41]; /* the type parameter's message */
extern const char D_15b942a[36]; /* "S_API_STACK_FRAMESIZE(s) >= nargs+1" */
extern const char D_15b97a1[8];  /* "vm_call" */
extern const char D_15b97a9[22]; /* "Parameters not passed" */
extern const char D_15bc7ae[28]; /* "attempt to index a %s value" */
extern const char D_15bc7ca[17]; /* "loop in settable" */

/* derived name: the names of the types, from none (-1) (vm-core.cpp) */
extern const char *const D_16bbfa0[14];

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

/* derived name: a structure's value under a number key: its table's
 * (getNumber, tlg_hks.h), the nil object without a table */
static inline HksObject structureNumber(const HksStruct *structure, float key)
{
    const HksTable *table = structure->table;
    if (table)
        return getNumber(table, key);
    return D_1557370;
}

#endif
