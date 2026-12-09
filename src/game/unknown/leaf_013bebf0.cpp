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
    if (!operandNumber(left, &number.number, &a) || !operandNumber(right, &number.number, &b))
        return false;
    number.number = a * b;
    result->type = 3;
    result->value = number;
    return true;
}

/* derived name: the VM's multiplication (Lua's Arith with OP_MUL): both operands
 * numbers, their product; else the metamethod "__mul" (event 5).
 * Reached through a table of the operators */
// NONMATCHING: 24/92 (single file), 316 bytes against 317: the second operand's tags are tested 4 then 3
// here (`cmp ebx, 4; jne`, the number's block the switch's next) where the base tests 3 then 4 (`cmp r14d, 3; je;
// cmp r14d, 4; jne`); the first operand's tests, the slots and the slow path are the base's, the registers follow
// Round 1699E, one diagnostic: the operands taken as Lua's own tonumber gives them (a pointer to the
// operand or to the room, null for neither): 344 bytes, 10/98: both operands stay in the frame behind
// their addresses. Not the base. See leaf_013beab0.cpp's note for the second operand's order (the block
// after the switch is the join here, the string arm in the base).
HksObject FUN_013bebf0(lua_State *s, HksObject left, HksObject right, const void *pc)
{
    HksObject result;
    if (multiplyNumbers(left, right, &result))
        return result;
    return operatorMetamethod(s, &left, &right, 5, "*", pc);
}
