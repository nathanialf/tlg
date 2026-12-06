/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"
#include "tlg_game_scriptcode.h"

/* derived names: Lua's retstat after the expression list: a call or a
 * vararg returns all its values (FUN_00daa450), a single call made a tail
 * call (opcode 36 when the call's opcode has no flag at +0x4 and a 9-bit B,
 * else 37, the B's width by the opcode's mode); one value is returned from
 * any register (FUN_00da8700), more from the next free ones; then RETURN
 * (opcode 9, B 8 bits wide) is coded, the expression popped and the pending record on top popped and destroyed */
// NONMATCHING: module-only (pops out of line with a second caller of each in the module); mini
// 91/151, 638 vs 651 bytes: RETURN's opcode is or'ed after the merge, the base folds it into each
// path's B (the B phi's constants at the first InstCombine)
void FUN_00dacf00(CodeGen016bb0c0 *self, int count) /* derived name */
{
    Expression016bb0c0 *e = self->functions.top->expressions.top;
    int first;
    if (e->kind == 14 || e->kind == 15) {
        FUN_00daa450(self, e);
        if (count == 1 && e->kind == 14) {
            ScriptFunction016bb0c0 *fs = self->functions.top;
            u32 i = SCRIPT_CODE(fs, e);
            const OpInfo00da77f0 &op = D_598aa20[i >> 25];
            if (op.unknown4 == 0 && (op.mode == 2 || op.mode == 4))
                i = (i & 0x3ffffff) | (36u << 25);
            else
                i = (i & 0x1ffffff) | (37u << 25);
            SCRIPT_CODE(fs, e) = i;
        }
        first = self->functions.top->activeCount;
        count = -1;
    } else if (count == 1) {
        first = FUN_00da8700(self, e);
    } else {
        toNextRegister(self, e);
        first = self->functions.top->activeCount;
    }
    code(self, (9u << 25) | (((count + 1) << 17) & 0x1fe0000) | (first & 0xff));
    self->functions.top->expressions.pop();
    ScriptFunction016bb0c0 *fs = self->functions.top;
    Pending016bb0c0 *pending = fs->pending.top;
    fs->pending.pop();
    pending->~Pending016bb0c0();
}
