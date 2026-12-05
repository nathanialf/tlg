/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: a string's number, nonzero when the characters read as
 * one (leaf_00d9f310.cpp) */
int FUN_00d9f310(const char *data, u64 length, float *number);

/* derived name: an arithmetic metamethod called for two operands (Lua's
 * call_binTM with luaG_aritherror's message: "operator %s is not supported
 * for %s %s"), the result left on top of the stack; the last argument is
 * handed on to the call (FUN_00dbc140, its body not written) */
void FUN_00dbc140(lua_State *state, const HksObject *left, const HksObject *right, int event,
                  const char *op, const void *pc);

/* derived name: an operand's number (Lua's tonumber): a number as it is,
 * a string that reads as one converted */
static inline bool operandNumber(const HksObject &value, float *number)
{
    const int type = value.type & 0xf;
    if (type == 4) {
        const HksString *string = static_cast<const HksString *>(value.value.pointer);
        float converted;
        if (!FUN_00d9f310(string->data, string->length(), &converted))
            return false;
        *number = converted;
        return true;
    }
    if (type == 3) {
        *number = value.value.number;
        return true;
    }
    return false;
}

/* derived name: the VM's unary minus (Lua's Arith with OP_UNM, the operand
 * given twice): both operands numbers, the first's negation; else the
 * metamethod "__unm" (event 11) called with three values' room and its
 * result taken off the stack. Reached through a table of the operators */
// NONMATCHING: 25/88 (single file): the base builds the number result in memory, the slot shared
// with the conversions' temporary (`mov [rbp-0x38], ebx; mov rdx, [rbp-0x38]`), and tests the first operand's
// tag 4 then 3, the second's 3 then 4; here the result's value is promoted (`xor ecx, ecx`)
HksObject FUN_013bf100(lua_State *s, HksObject left, HksObject right, const void *pc)
{
    float a;
    float b;
    if (operandNumber(left, &a) && operandNumber(right, &b)) {
        HksObject result;
        result.type = 3;
        result.value.number = -a;
        return result;
    }
    if (s->top + 3 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 3);
    FUN_00dbc140(s, &left, &right, 11, "-", pc);
    return *--s->top;
}
