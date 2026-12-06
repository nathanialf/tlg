/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_arith.h"

/* derived name: the sum of two operands that are both numbers (the
 * operator's fast path), false when one is not; the result's value is the
 * room the strings convert into */
static inline bool addNumbers(HksObject left, HksObject right, HksObject *result)
{
    HksValue number;
    float a;
    if (!operandNumber(left, &number.number, &a))
        return false;
    float b = right.value.number;
    const int type = right.type & 0xf;
    if (type != 3) {
        if (type != 4)
            return false;
        const HksString *string = static_cast<const HksString *>(right.value.pointer);
        if (!FUN_00d9f310(string->data, string->length(), &number.number))
            return false;
        b = number.number;
    }
    number.number = a + b;
    result->type = 3;
    result->value = number;
    return true;
}

/* derived name: the VM's addition (Lua's Arith with OP_ADD): both operands
 * numbers, their sum; else the metamethod "__add" (event 3).
 * Reached through a table of the operators */
// NONMATCHING: 33/92 (single file), 316 bytes against 317: the second operand's tags are tested 3 then 4 as
// the base's (its number read ahead of the tag test), but its number reaches the sum as a float (`vmovd xmm0, r12d`
// on the number's edge, `vmovss xmm0, [rbp-0x38]` after the conversion) where the base carries it as an integer
// (`mov r15d, [rbp-0x38]`, both `vmovd` in the sum's block); the registers follow
HksObject FUN_013be970(lua_State *s, HksObject left, HksObject right, const void *pc)
{
    HksObject result;
    if (addNumbers(left, right, &result))
        return result;
    return operatorMetamethod(s, &left, &right, 3, "+", pc);
}
