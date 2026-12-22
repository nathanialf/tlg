/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_arith.h"

/* derived name: the power of two operands that are both numbers (the
 * operator's fast path), false when one is not; the result's value is the
 * room the strings convert into */
static inline bool raiseNumbers(HksObject left, HksObject right, HksObject *result)
{
    HksValue number;
    float a;
    float b;
    if (!operandNumber(left, &number.number, &a) || !secondOperandNumber(right, &number.number, &b))
        return false;
    number.number = powf(a, b);
    result->type = 3;
    result->value = number;
    return true;
}

/* derived name: the VM's power (Lua's Arith with OP_POW): both operands
 * numbers, their power; else the metamethod "__pow" (event 8).
 * Reached through a table of the operators */
HksObject FUN_013befc0(lua_State *s, HksObject left, HksObject right, const void *pc)
{
    HksObject result;
    if (raiseNumbers(left, right, &result))
        return result;
    return operatorMetamethod(s, &left, &right, 8, "^", pc);
}
