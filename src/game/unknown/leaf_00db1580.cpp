/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

void FUN_00db0cc0(CodeGen016bb0c0 *self, u32 from, int n); /* derived name: Lua's luaK_nil */

/* derived names: Lua's discharge2reg: an expression's value put in a
 * register: nil (kind 1) by a LOADNIL, false and true (2, 3) by opcode 13
 * with B set for true, a constant (4) and a number (5, made a constant) by
 * opcode 25, the instruction of a value not yet placed (12) given the
 * register as its A, a value in another register (13, and the kind 16)
 * moved by opcode 7; any other kind is left as it is. The expression is
 * then a value in that register. */
// NONMATCHING: module-only (numberConstant is the link's inline: a mini with leaf_00daf320.cpp), 2 compiles: 377/393 bytes there, every block the base's; residual the operand order in two blocks: the true/false block reads the register's byte before the `sete` (base after), and the constant's block is merged with the number's from the shift on (base: its own `mov ebx, info; movzx eax, r14b; shl ebx, 8`, merged from the `or`).
void FUN_00db1580(CodeGen016bb0c0 *self, Expression016bb0c0 *e, int reg) /* derived name */
{
    FUN_00da7fc0(self, e);
    switch (e->kind) {
    case 1:
        FUN_00db0cc0(self, reg, 1);
        break;
    case 2:
    case 3:
        code(self, SCRIPT_ABC(13, reg, e->kind == 2, 0));
        break;
    case 4:
        codeABx(self, 25, reg, e->info);
        break;
    case 5:
        codeABx(self, 25, reg, numberConstant(self, e->number));
        break;
    case 12: {
        u32 &i = SCRIPT_CODE(self->functions.top, e);
        i = (i & 0xffffff00) | ((u32)reg & 0xff);
        break;
    }
    case 13:
    case 16:
        if (reg != e->info)
            code(self, SCRIPT_ABC(7, reg, e->info & 0xff, 0));
        break;
    default:
        return;
    }
    e->info = reg;
    e->kind = 13;
}
