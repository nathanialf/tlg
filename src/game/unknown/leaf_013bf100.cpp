/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_arith.h"

/* derived name: the negation of two operands that are both numbers (the
 * operator's fast path), false when one is not; the result's value is the
 * room the strings convert into */
static inline bool negateNumbers(HksObject left, HksObject right, HksObject *result)
{
    HksValue number;
    float a;
    float b;
    if (!operandNumber(left, &number.number, &a) || !secondOperandNumber(right, &number.number, &b))
        return false;
    number.number = -a;
    result->type = 3;
    result->value = number;
    return true;
}

/* derived name: the VM's unary minus (Lua's Arith with OP_UNM, the operand
 * given twice): both operands numbers, the first's negation; else the
 * metamethod "__unm" (event 11). Reached through a table of the operators */
HksObject FUN_013bf100(lua_State *s, HksObject left, HksObject right, const void *pc)
{
    HksObject result;
    if (negateNumbers(left, right, &result))
        return result;
    return operatorMetamethod(s, &left, &right, 11, "-", pc);
}
