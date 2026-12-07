/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

void FUN_00db0df0(Object016bb0c0 *self, int op, Expression016bb0c0 *e1,
                  Expression016bb0c0 *e2); /* derived name */

/* derived name: the jumps of a list that test and set a value (TESTSET,
 * opcode 0x3d) made plain tests (opcode 1) of the value's register (Lua's
 * removevalues with patchtestreg to no register) */
static inline void removeValues(Object016bb0c0 *self, int list)
{
    for (; list != -1; list = jumpTarget(self->functions.top, list)) {
        u32 *i = reinterpret_cast<u32 *>(FUN_00db1e60(self, list));
        if ((*i & 0xfe000000) == 0x7a000000)
            *i = SCRIPT_ABC(1, *i >> 17, 0, (*i >> 8) & 0xff);
    }
}

/* derived names: slot 114 of the vtable at 0x16bb0c0, a unary operator
 * applied to the expression on top (Lua's luaK_prefix): minus (0) folded
 * on a number or coded as UNM (0x35) against a zero number, the value in a
 * register first and its type unknown; not (1) as Lua's codenot, the
 * result a boolean (type 1) and the jump lists swapped without values;
 * length (2) coded as LEN (0x37) */
void FUN_00da5000(Object016bb0c0 *self, int op) /* derived name */
{
    Expression016bb0c0 zero(5, 0, 3);
    Expression016bb0c0 *e = self->functions.top->expressions.top;
    switch (op) {
    case 0:
        if (e->kind != 5 || e->trueJumps != -1 || e->falseJumps != -1) {
            FUN_00da8700(self, e);
            e->type = -1;
        }
        FUN_00db0df0(self, 0x35, e, &zero);
        break;
    case 1: {
        FUN_00da7fc0(self, e);
        switch (e->kind) {
        case 1:
        case 3:
            e->kind = 2;
            e->type = 1;
            break;
        case 2:
        case 4:
        case 5:
            e->kind = 3;
            e->type = 1;
            break;
        case 11: {
            u8 *control = FUN_00db1e60(self, e->info);
            *control = !*control;
            break;
        }
        case 12:
        case 13:
            if (e->kind != 13) {
                reserveRegisters(self, 1);
                FUN_00db1580(self, e, self->functions.top->freeRegister - 1);
            }
            freeExpression(self, e);
            e->info = code(self, SCRIPT_ABC(0x36, 0, e->info, 0));
            e->kind = 12;
            e->type = 1;
            break;
        }
        int trueJumps = e->trueJumps;
        e->trueJumps = e->falseJumps;
        e->falseJumps = trueJumps;
        removeValues(self, e->falseJumps);
        removeValues(self, e->trueJumps);
        break;
    }
    case 2:
        FUN_00da8700(self, e);
        FUN_00db0df0(self, 0x37, e, &zero);
        break;
    }
}
