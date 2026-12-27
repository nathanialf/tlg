/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: a jump on an expression's value (Lua's jumponcond): a
 * relocatable NOT (opcode 0x36) is taken back (the last instruction and its
 * line popped) and its operand tested (TEST, 1) against the condition
 * negated; else the value in a register, given back, and tested and set
 * (TESTSET, 0x3d, A no register, B 8 bits); returns the jump coded after.
 * The kind is asked once (0xdb1f99): the way out of the NOT test goes to the
 * discharge with no second test (0xdb2033 to 0xdb207b) */
int FUN_00db1f70(Object016bb0c0 *self, Expression016bb0c0 *e, int condition) /* derived name */
{
    switch (e->kind) {
    case 12: {
        const u32 i = SCRIPT_CODE(self->functions.top, e);
        if ((i & 0xfe000000) == 0x6c000000) {
            self->functions.top->code.pop();
            self->functions.top->lines.pop();
            code(self, SCRIPT_ABC(1, i >> 17, 0, !condition));
            return codeJump(self);
        }
    }
        /* fall through */
    default:
        reserveRegisters(self, 1);
        FUN_00db1580(self, e, self->functions.top->freeRegister - 1);
        break;
    case 13:
        break;
    }
    freeExpression(self, e);
    codeABC(self, 0x3d, 0xff, e->info, condition);
    return codeJump(self);
}
