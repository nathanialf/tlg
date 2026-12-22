/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_arith.h"

/* derived name: the product of two operands that are both numbers (the
 * operator's fast path), false when one is not; the result's value is the
 * room the strings convert into */
static inline bool multiplyNumbers(HksObject left, HksObject right, HksObject *result)
{
    HksValue number;
    float a;
    float b;
    if (!operandNumber(left, &number.number, &a) || !secondOperandNumber(right, &number.number, &b))
        return false;
    number.number = a * b;
    result->type = 3;
    result->value = number;
    return true;
}

/* derived name: the VM's multiplication (Lua's Arith with OP_MUL): both operands
 * numbers, their product; else the metamethod "__mul" (event 5).
 * Reached through a table of the operators */
HksObject FUN_013bebf0(lua_State *s, HksObject left, HksObject right, const void *pc)
{
    HksObject result;
    if (multiplyNumbers(left, right, &result))
        return result;
    return operatorMetamethod(s, &left, &right, 5, "*", pc);
}
