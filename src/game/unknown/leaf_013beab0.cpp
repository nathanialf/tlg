/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_arith.h"

/* derived name: the difference of two operands that are both numbers (the
 * operator's fast path), false when one is not; the result's value is the
 * room the strings convert into */
static inline bool subtractNumbers(HksObject left, HksObject right, HksObject *result)
{
    HksValue number;
    float a;
    float b;
    if (!operandNumber(left, &number.number, &a) || !operandNumber(right, &number.number, &b))
        return false;
    number.number = a - b;
    result->type = 3;
    result->value = number;
    return true;
}

/* derived name: the VM's subtraction (Lua's Arith with OP_SUB): both operands
 * numbers, their difference; else the metamethod "__sub" (event 4).
 * Reached through a table of the operators */
// NONMATCHING: 24/92 (single file), 316 bytes against 317: the second operand's tags are tested 4 then 3
// here (`cmp ebx, 4; jne`, the number's block the switch's next) where the base tests 3 then 4 (`cmp r14d, 3; je;
// cmp r14d, 4; jne`); the first operand's tests, the slots and the slow path are the base's, the registers follow
// Round 1699E, one diagnostic: operandNumber out of line in a second unit of a mini (inlined by the
// link): the same 24/92 at 316 bytes, the second operand still 4 then 3. Read from the build: its
// string arm does follow the tests (`cmp ebx, 4; jne; <string>; jmp; cmp ebx, 3; jne`), so the
// block after the switch in the IR is the join (the subtraction), where the base's is the string
// arm (cookbook 1720: the next block's case is compared last). The order is made where the two
// calls are joined in subtractNumbers, not in operandNumber.
HksObject FUN_013beab0(lua_State *s, HksObject left, HksObject right, const void *pc)
{
    HksObject result;
    if (subtractNumbers(left, right, &result))
        return result;
    return operatorMetamethod(s, &left, &right, 4, "-", pc);
}
