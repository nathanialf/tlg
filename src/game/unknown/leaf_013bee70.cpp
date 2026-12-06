/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_arith.h"
#include "tlg_libc.h"

/* derived name: the remainder of two operands that are both numbers (the
 * operator's fast path, Lua's luai_nummod: a - floor(a / b) * b), false
 * when one is not; the result's value is the room the strings convert
 * into */
static inline bool modNumbers(HksObject left, HksObject right, HksObject *result)
{
    HksValue number;
    float a;
    float b;
    if (!operandNumber(left, &number.number, &a) || !operandNumber(right, &number.number, &b))
        return false;
    number.number = a - floorf(a / b) * b;
    result->type = 3;
    result->value = number;
    return true;
}

/* derived name: the VM's remainder (Lua's Arith with OP_MOD): both operands
 * numbers, their remainder; else the metamethod "__mod" (event 7). Reached
 * through a table of the operators */
// NONMATCHING: FUN_013bed30's class, 330 bytes against 331 (24/95 single file): the second operand's tags
// tested 4 then 3 here where the base tests 3 then 4; the registers follow
HksObject FUN_013bee70(lua_State *s, HksObject left, HksObject right, const void *pc)
{
    HksObject result;
    if (modNumbers(left, right, &result))
        return result;
    return operatorMetamethod(s, &left, &right, 7, "%", pc);
}
