/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_parser.h"

/* derived names: the jump-list code of leaf_00dacb80.cpp (Lua's luaK_concat,
 * luaK_goiftrue and jumponcond), written there over the same class as
 * Compiler00dacb80 */
void FUN_00dacb80(CodeGen016bb0c0 *self, int *list, int jump);                 /* derived name */
void FUN_00da7a60(CodeGen016bb0c0 *self, Expression016bb0c0 *e);               /* derived name */
int FUN_00db1f70(CodeGen016bb0c0 *self, Expression016bb0c0 *e, int condition); /* derived name */

/* derived name: a number constant with no jumps pending (Lua's isnumeral) */
static inline bool isNumeral(const Expression016bb0c0 *e)
{
    return e->kind == 5 && e->trueJumps == -1 && e->falseJumps == -1;
}

/* derived name: codes a jump with the pending jump list joined to it (Lua's
 * luaK_jump) */
static inline int codeJump(CodeGen016bb0c0 *self)
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    int pending = fs->pendingJumps;
    fs->pendingJumps = -1;
    int jump = code(self, 0x38fffe00);
    FUN_00dacb80(self, &jump, pending);
    return jump;
}

/* derived name: jumps when the expression is false (Lua's luaK_goiffalse:
 * nil (1) and false (3) never jump, true (2) always, a comparison (11) by
 * its own jump), the jumps when true patched here */
static inline void goIfFalse(CodeGen016bb0c0 *self, Expression016bb0c0 *e)
{
    FUN_00da7fc0(self, e);
    int jump;
    switch (e->kind) {
    case 1:
    case 3:
        jump = -1;
        break;
    case 2:
        jump = codeJump(self);
        break;
    case 11:
        jump = e->info;
        break;
    default:
        jump = FUN_00db1f70(self, e, 1);
        break;
    }
    FUN_00dacb80(self, &e->trueJumps, jump);
    ScriptFunction016bb0c0 *fs = self->functions.top;
    int list = e->falseJumps;
    fs->lastTarget = fs->code.count;
    FUN_00dacb80(self, &self->functions.top->pendingJumps, list);
    e->falseJumps = -1;
}

/* derived names: slot 127 of the vtable at 0x16bb0c0, a binary operator
 * after its first operand (Lua's luaK_infix): "and" and "or" jump on the
 * operand, a concatenation puts it in the next register, an arithmetic
 * operator leaves a number constant for folding, otherwise the operand is
 * made a register or constant and its declared type dropped (an arithmetic
 * operand keeps a number's, 3); then the second operand's expression is
 * pushed */
void FUN_00da53f0(CodeGen016bb0c0 *self, int op) /* derived name */
{
    Expression016bb0c0 *e = self->functions.top->expressions.top;
    switch (op) {
    case OPR_AND:
        FUN_00da7a60(self, e);
        break;
    case OPR_OR:
        goIfFalse(self, e);
        break;
    case OPR_CONCAT:
        toNextRegister(self, e);
        break;
    case OPR_ADD:
    case OPR_SUB:
    case OPR_MUL:
    case OPR_DIV:
    case OPR_MOD:
    case OPR_POW:
        if (!isNumeral(e)) {
            FUN_00daadc0(self, e);
            if (e->type != 3)
                e->type = -1;
        }
        break;
    default:
        FUN_00daadc0(self, e);
        e->type = -1;
        break;
    }
    self->functions.top->expressions.push();
}
