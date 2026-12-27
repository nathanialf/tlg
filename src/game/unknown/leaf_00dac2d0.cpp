/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: slot 82 of the vtable at 0x16bb0c0 (its pointer at 0x16bb360):
 * the end of a call's arguments (Lua's funcargs): the arguments'
 * expression popped; unless it leaves open results (kinds 14 and 15) it is
 * put in the next register (when there is one) and the arguments counted
 * from the function's register; the call coded by the function's type (10
 * opcode 3, 9 opcode 2, else 0x1e) and the function's expression made the
 * call (kind 14); the line given stored where the pointer at +0xc20
 * points and the registers above the function's given back. Each type codes
 * its own call: the three are one from 0xdac406 on */
void FUN_00dac2d0(Object016bb0c0 *self, int line) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    Expression016bb0c0 *args = fs->expressions.top;
    fs->expressions.pop();
    Expression016bb0c0 *f = self->functions.top->expressions.top;
    u32 base = f->info;
    int count;
    if ((args->kind & ~1) == 14) {
        count = -1;
    } else {
        if (args->kind != 0)
            toNextRegister(self, args);
        count = self->functions.top->freeRegister - (base + 1);
    }
    switch (f->type) {
    case 9:
        initExpression(f, 14, code(self, SCRIPT_ABC(2, base, count + 1, 2)), -1);
        break;
    case 10:
        initExpression(f, 14, code(self, SCRIPT_ABC(3, base, count + 1, 2)), -1);
        break;
    default:
        initExpression(f, 14, code(self, SCRIPT_ABC(0x1e, base, count + 1, 2)), -1);
        break;
    }
    *self->functions.top->lines.top = line;
    self->functions.top->freeRegister = base + 1;
}
