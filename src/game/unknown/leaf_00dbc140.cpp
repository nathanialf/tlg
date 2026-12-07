/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_arith.h"
#include "tlg_hks_load.h"

/* derived names: the names of the types, from none (-1) (leaf_00dd38c0.cpp)
 * and the call of the function below the frame's top nargs values
 * (leaf_00d95e60.cpp) */
extern const char *const D_16bbfa0[14];
void FUN_00dd60c0(lua_State *state, s64 nargs, int nresults, const void *pc);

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

/* vm_call (the name from its assertion message), inlined: the function and
 * its arguments must be in the frame */
inline void vm_call(lua_State *s, int nargs, int nresults, const void *pc)
{
    if (!(argumentCount(s) >= nargs + 1)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xaaabbbce, "S_API_STACK_FRAMESIZE(s) >= nargs+1", "vm_call",
               "Parameters not passed", HKS_VM_CORE_INL_FILE, 38);
        __builtin_trap();
    }
    FUN_00dd60c0(s, nargs, nresults, pc);
}

/* derived name: an operator's metamethod called for two operands (Lua's
 * call_binTM): the left operand's, else the right's (events 10 and 11 are
 * the unary operators, whose message names one operand), else the error
 * "operator %s is not supported for ..."; then the method and both operands
 * pushed and called for one result */
// NONMATCHING: 538 bytes for 537, single-unit (round 1332E, 3 compiles): every instruction the base's
// up to the end; the call of FUN_00dd60c0 is a tail call in the base (`jmp` after the guard's check) and a
// call here: the operands' copies' llvm.lifetime.end follow the call (isInTailCallPosition refuses).
// Round 1338E: Lua's callTMres as a static helper copying straight from the operands (no copies)
// gives the tail jump but loses the stack copies and the guard (481 bytes): the base's copies are
// temporaries with no lifetime.end after the call (clang's argument temporaries or an inlined byval
// copy carry none). Next: the operands handed over as such a temporary
void FUN_00dbc140(lua_State *s, const HksObject *left, const HksObject *right, int event,
                  const char *op, const void *pc)
{
    const int leftType = left->type;
    HksObject method = FUN_00ddc390(s, *left, event);
    if (!(method.type & 0xf))
        method = FUN_00ddc390(s, *right, event);
    if (!(method.type & 0xf)) {
        const char *leftName = hksi_lua_typename(s, leftType & 0xf);
        if ((event & ~1) == 10)
            FUN_00d9cfb0(s, "operator %s is not supported for %s %s", op, op, leftName);
        else
            FUN_00d9cfb0(s, "operator %s is not supported for %s %s %s", op, leftName, op,
                         hksi_lua_typename(s, right->type & 0xf));
    }
    HksObject *top = s->top;
    const HksObject a = *left;
    const HksObject b = *right;
    top[0] = method;
    top[1] = a;
    top[2] = b;
    s->top = top + 3;
    vm_call(s, 2, 1, pc);
}
