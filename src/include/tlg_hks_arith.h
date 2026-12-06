/* Havok Script's arithmetic operators as the VM's out-of-line entries reach
 * them (0x13be970 to 0x13bf100): what the six share. The names are derived. */
#ifndef TLG_HKS_ARITH_H
#define TLG_HKS_ARITH_H

#include "tlg_hks.h"

/* derived name: a value's eight bytes without its tag (the union of
 * HksObject), the room a string's number is converted into */
typedef decltype(HksObject().value) HksValue;

/* derived name: a string's number, nonzero when the characters read as
 * one (leaf_00d9f310.cpp) */
int FUN_00d9f310(const char *data, u64 length, float *number);

/* derived name: an arithmetic metamethod called for two operands (Lua's
 * call_binTM with luaG_aritherror's message: "operator %s is not supported
 * for %s %s"), the result left on top of the stack; the last argument is
 * handed on to the call (FUN_00dbc140, its body not written) */
void FUN_00dbc140(lua_State *state, const HksObject *left, const HksObject *right, int event,
                  const char *op, const void *pc);

/* derived name: an operand's number (Lua's tonumber): a string that reads
 * as one converted into `converted` and taken from there; else the value
 * as a number, true when the operand is one */
static inline bool operandNumber(const HksObject &value, float *converted, float *number)
{
    const int type = value.type & 0xf;
    if (type == 3) {
        *number = value.value.number;
        return true;
    }
    if (type == 4) {
        const HksString *string = static_cast<const HksString *>(value.value.pointer);
        if (FUN_00d9f310(string->data, string->length(), converted)) {
            *number = *converted;
            return true;
        }
    }
    return false;
}

/* derived name: an operator's metamethod called with three values' room
 * and its result taken off the stack (the operators' slow path) */
static inline HksObject operatorMetamethod(lua_State *s, const HksObject *left,
                                           const HksObject *right, int event, const char *op,
                                           const void *pc)
{
    if (s->top + 3 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 3);
    FUN_00dbc140(s, left, right, event, op, pc);
    const HksObject value = s->top[-1];
    --s->top;
    return value;
}

#endif
