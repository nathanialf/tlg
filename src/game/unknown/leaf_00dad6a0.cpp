/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived name: activates the locals the function on top declared last (as
 * Lua's adjustlocalvars: each one's start the current pc, by its index
 * among the active ones), after FUN_00da7410; then pops the expression on
 * top, empties the slots and, when the int at +0x7de4 is set, destroys and
 * pops the pending records on top */
void FUN_00dad6a0(CodeGen016bb0c0 *self) /* derived name */
{
    FUN_00da7410(self, self->functions.top->unknown17b0, self->unknown7de4);
    activateLocals(self, self->functions.top->unknown17b0);
    self->functions.top->expressions.pop();
    self->functions.top->slots.clear();
    if (self->unknown7de4) {
        Pending016bb0c0 *pending = self->functions.top->pending.top;
        self->functions.top->pending.pop();
        pending->~Pending016bb0c0();
    }
}
