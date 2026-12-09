/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_arith.h"

/* derived name: the quotient of two operands that are both numbers (the
 * operator's fast path), false when one is not; the result's value is the
 * room the strings convert into */
static inline bool divideNumbers(HksObject left, HksObject right, HksObject *result)
{
    HksValue number;
    float a;
    float b;
    if (!operandNumber(left, &number.number, &a) || !operandNumber(right, &number.number, &b))
        return false;
    number.number = a / b;
    result->type = 3;
    result->value = number;
    return true;
}

/* derived name: the VM's division (Lua's Arith with OP_DIV): both operands
 * numbers, their quotient; else the metamethod "__div" (event 6).
 * Reached through a table of the operators */
// NONMATCHING: 24/92 (single file), 316 bytes against 317: the second operand's tags are tested 4 then 3
// here (`cmp ebx, 4; jne`, the number's block the switch's next) where the base tests 3 then 4 (`cmp r14d, 3; je;
// cmp r14d, 4; jne`); the first operand's tests, the slots and the slow path are the base's, the registers follow
// Round 1699E: no diagnostic of its own: leaf_013beab0.cpp's (the operand helper out of line in a
// second unit: no change) and leaf_013bebf0.cpp's (a pointer-returning helper: 344 bytes) speak for
// this copy: the order is made where the two calls are joined.
HksObject FUN_013bed30(lua_State *s, HksObject left, HksObject right, const void *pc)
{
    HksObject result;
    if (divideNumbers(left, right, &result))
        return result;
    return operatorMetamethod(s, &left, &right, 6, "/", pc);
}
