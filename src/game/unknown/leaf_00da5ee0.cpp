/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

// NONMATCHING: 719 bytes for 732 in the module: the base keeps the address of the functions' top
// (`lea r13, [rbx+0x7dc8]`, set in both arms) for the reload before the pending records' pop and takes
// rbx for self, where the build reloads from self (r15); the rest follows the registers
/* derived name: ends an assignment's target: unless the int at +0x7de0 is
 * set, the value in the last register (typed as the pending records' slot on
 * top) is stored into the target on top (FUN_00da61c0) and that slot
 * popped; then the target is popped and, when asked (1), the pending
 * records on top are destroyed and popped */
void FUN_00da5ee0(CodeGen016bb0c0 *self, int popPending) /* derived name */
{
    if (!self->unknown7de0) {
        ScriptFunction016bb0c0 *fs = self->functions.top;
        Expression016bb0c0 value;
        initExpression(&value, 13, fs->freeRegister - 1, -1);
        Pending016bb0c0 *pending = fs->pending.top;
        value.type = pending->first.top->type;
        value.structure = pending->first.top->structure;
        FUN_00da61c0(self, fs->targets.top, &value);
        pending->first.pop();
    }
    self->unknown7de0 = 0;
    self->functions.top->targets.pop();
    if (popPending == 1) {
        Pending016bb0c0 *pending = self->functions.top->pending.top;
        self->functions.top->pending.pop();
        pending->~Pending016bb0c0();
    }
}
