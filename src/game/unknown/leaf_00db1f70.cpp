/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: a jump on an expression's value (Lua's jumponcond): a
 * relocatable NOT (opcode 0x36) is taken back (the last instruction and its
 * line popped) and its operand tested (TEST, 1) against the condition
 * negated; else the value in a register, given back, and tested and set
 * (TESTSET, 0x3d, A no register, B 8 bits); returns the jump coded after */
// NONMATCHING: 1463/1480 single-unit, the shape and both pops the base's: registers only: the base keeps
// &self->functions.top in a stack slot (`lea rax, [r15+0x7dc8]; mov [rbp-0x40], rax`, loads through it) and
// the condition at [rbp-0x44] with the canary pointer moved to r14; this build folds the address into each load
int FUN_00db1f70(Object016bb0c0 *self, Expression016bb0c0 *e, int condition) /* derived name */
{
    if (e->kind == 12) {
        const u32 i = SCRIPT_CODE(self->functions.top, e);
        if ((i & 0xfe000000) == 0x6c000000) {
            self->functions.top->code.pop();
            self->functions.top->lines.pop();
            code(self, SCRIPT_ABC(1, i >> 17, 0, !condition));
            return codeJump(self);
        }
    }
    if (e->kind != 13) {
        reserveRegisters(self, 1);
        FUN_00db1580(self, e, self->functions.top->freeRegister - 1);
    }
    freeExpression(self, e);
    code(self, (0x3du << 25) | 0xff | (((u32)e->info << 17) & 0x1fe0000) |
                   (((u32)condition << 8) & 0x1ff00));
    return codeJump(self);
}
