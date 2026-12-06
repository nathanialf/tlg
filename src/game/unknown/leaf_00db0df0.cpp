/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived name: Lua's isnumeral: a number constant (kind 5) with no
 * jumps pending */
static inline bool isNumeral(const Expression016bb0c0 *e)
{
    return e->kind == 5 && e->trueJumps == -1 && e->falseJumps == -1;
}

/* derived name: Lua's constfolding over the VM's opcodes (0x28 add, 0x2a
 * sub, 0x2c mul, 0x2e div, 0x30 mod, 0x32 pow, 0x35 unm, 0x37 len): the
 * result in the first number; no folding for a division by zero or a
 * length */
static inline bool constFolding(int op, Expression016bb0c0 *e1, Expression016bb0c0 *e2)
{
    if (!isNumeral(e1) || !isNumeral(e2))
        return false;
    float v1 = e1->number;
    float v2 = e2->number;
    float r;
    switch (op) {
    case 0x28:
        r = v1 + v2;
        break;
    case 0x2a:
        r = v1 - v2;
        break;
    case 0x2c:
        r = v1 * v2;
        break;
    case 0x2e:
        if (v2 == 0)
            return false;
        r = v1 / v2;
        break;
    case 0x30:
        if (v2 == 0)
            return false;
        r = v1 - floorf(v1 / v2) * v2;
        break;
    case 0x32:
        r = powf(v1, v2);
        break;
    case 0x35:
        r = -v1;
        break;
    case 0x37:
        return false;
    default:
        r = 0;
        break;
    }
    e1->number = r;
    return true;
}

/* derived names: Lua's codearith: an arithmetic operation folded when both
 * operands are numbers, else coded on their registers or constants (the
 * second none for unm and len) as a relocatable expression; the result's
 * type then follows the operands' (a number from numbers, len's a number
 * from a string, a table or a structure, 0x3c's a string from a number or
 * a string and a string or a number) */
// NONMATCHING: 114/179, 667 vs 663: only the arithmetic cases' type test: the base compares e2's type with
// e1's loaded value (`cmp eax, [r14 + 0x60]`), this build with 3 (GVN's equality from `e1->type == 3`), and
// its -1 store then shares the return instead of a duplicated epilogue
void FUN_00db0df0(CodeGen016bb0c0 *self, int op, Expression016bb0c0 *e1,
                  Expression016bb0c0 *e2) /* derived name */
{
    if (constFolding(op, e1, e2))
        return;
    u32 o2 = (op != 0x35 && op != 0x37) ? FUN_00daadc0(self, e2) : 0;
    u32 o1 = FUN_00daadc0(self, e1);
    if (o1 > o2) {
        freeExpression(self, e1);
        freeExpression(self, e2);
    } else {
        freeExpression(self, e2);
        freeExpression(self, e1);
    }
    e1->info = code(self, SCRIPT_ABC(op, 0, o1, o2));
    e1->kind = 12;
    switch (op) {
    case 0x28:
    case 0x2a:
    case 0x2c:
    case 0x2e:
    case 0x30:
    case 0x32:
    case 0x35:
        if (e1->type != 3 || e2->type != e1->type)
            e1->type = -1;
        break;
    case 0x37:
        e1->type = e1->type == 4 || e1->type == 5 || e1->type == 12 ? 3 : -1;
        break;
    case 0x3c:
        e1->type = (e1->type == 3 || e1->type == 4) && (e2->type == 4 || e2->type == 3) ? 4 : -1;
        break;
    }
}
