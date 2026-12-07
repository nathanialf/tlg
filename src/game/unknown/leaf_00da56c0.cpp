/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"
#include "tlg_hks_parser.h"

/* the pop kept as a function of its own (leaf_013bdca0.cpp) */
extern template void ChunkStack<Expression016bb0c0, 8>::pop();

void FUN_00db0df0(Object016bb0c0 *self, int op, Expression016bb0c0 *e1,
                  Expression016bb0c0 *e2); /* derived name: Lua's codearith */
void FUN_00db1090(Object016bb0c0 *self, int op, int condition, Expression016bb0c0 *left,
                  Expression016bb0c0 *right); /* derived name: Lua's codecomp */

/* derived names: slot 116 of the vtable at 0x16bb0c0, a binary operator
 * after its second operand (Lua's luaK_posfix): the second operand popped
 * and the operation coded into the first: arithmetic by FUN_00db0df0 (0x28
 * add to 0x32 pow), a concatenation joined to one that follows it (0x3c)
 * or coded, its type a string (4) when both are, comparisons by
 * FUN_00db1090 (4 eq, 0x38 lt, 0x3a le, the condition 0 for the negated
 * ones), "and" and "or" joining the jump lists, the result of the declared
 * type both operands share */
void FUN_00da56c0(Object016bb0c0 *self, int op) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    Expression016bb0c0 *e2 = fs->expressions.top;
    fs->expressions.pop();
    Expression016bb0c0 *e1 = self->functions.top->expressions.top;
    switch (op) {
    case OPR_ADD:
        FUN_00db0df0(self, 0x28, e1, e2);
        break;
    case OPR_SUB:
        FUN_00db0df0(self, 0x2a, e1, e2);
        break;
    case OPR_MUL:
        FUN_00db0df0(self, 0x2c, e1, e2);
        break;
    case OPR_DIV:
        FUN_00db0df0(self, 0x2e, e1, e2);
        break;
    case OPR_MOD:
        FUN_00db0df0(self, 0x30, e1, e2);
        break;
    case OPR_POW:
        FUN_00db0df0(self, 0x32, e1, e2);
        break;
    case OPR_CONCAT:
        if (e2->trueJumps != e2->falseJumps)
            FUN_00da8700(self, e2);
        else
            FUN_00da7fc0(self, e2);
        if (e2->kind == 12 && (SCRIPT_CODE(self->functions.top, e2) & 0xfe000000) == 0x78000000) {
            freeExpression(self, e1);
            const u32 i = SCRIPT_CODE(self->functions.top, e2);
            const u32 b = e1->info;
            u32 set;
            switch (D_598aa20[i >> 25].mode) {
            case 2:
            case 4:
                set = (i & 0xfc01ffff) | ((b << 17) & 0x3fe0000);
                break;
            default:
                set = (i & 0xfe01ffff) | ((b << 17) & 0x1fe0000);
                break;
            }
            SCRIPT_CODE(self->functions.top, e2) = set;
            e1->kind = 12;
            e1->info = e2->info;
        } else {
            toNextRegister(self, e2);
            FUN_00db0df0(self, 0x3c, e1, e2);
        }
        e1->type = e1->type == 4 && e2->type == 4 ? 4 : -1;
        break;
    case OPR_EQ:
        FUN_00db1090(self, 4, 1, e1, e2);
        break;
    case OPR_NE:
        FUN_00db1090(self, 4, 0, e1, e2);
        break;
    case OPR_LT:
        FUN_00db1090(self, 0x38, 1, e1, e2);
        break;
    case OPR_LE:
        FUN_00db1090(self, 0x3a, 1, e1, e2);
        break;
    case OPR_GT:
        FUN_00db1090(self, 0x38, 0, e1, e2);
        break;
    case OPR_GE:
        FUN_00db1090(self, 0x3a, 0, e1, e2);
        break;
    case OPR_AND: {
        int type = -1;
        HksStructurePrototype *structure = 0;
        if (e1->type == e2->type && (e1->type != 12 || e1->structure == e2->structure)) {
            type = e1->type;
            structure = e1->structure;
        }
        FUN_00da7fc0(self, e2);
        FUN_00dacb80(self, &e2->falseJumps, e1->falseJumps);
        *e1 = *e2;
        e1->type = type;
        e1->structure = structure;
        break;
    }
    case OPR_OR: {
        int type = -1;
        HksStructurePrototype *structure = 0;
        if (e1->type == e2->type && (e1->type != 12 || e1->structure == e2->structure)) {
            type = e1->type;
            structure = e1->structure;
        }
        FUN_00da7fc0(self, e2);
        FUN_00dacb80(self, &e2->trueJumps, e1->trueJumps);
        *e1 = *e2;
        e1->type = type;
        e1->structure = structure;
        break;
    }
    default:
        break;
    }
}
