/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: slot 80 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb350): the expression on top made a value, as Lua's luaK_exp2val:
 * with no jumps pending (its two lists equal) its variables discharged
 * (FUN_00da7fc0), else put in a register (FUN_00da8700), as a tail call.
 * Method unknown. */
void FUN_00daaac0(CodeGen016bb0c0 *self) /* derived name */
{
    Expression016bb0c0 *e = self->functions.top->expressions.top;
    if (e->trueJumps == e->falseJumps) {
        FUN_00da7fc0(self, e);
    } else {
        FUN_00da8700(self, e);
    }
}
