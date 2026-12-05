/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: slot 87 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb388; the family of FUN_00da5be0, home BytecodeReader.cpp): the
 * expression on top of the function compiled on top made to keep all its
 * results (FUN_00daa450), then the pending record on top popped and
 * destroyed (FUN_013be1a0, a tail call), as FUN_00daf030 ends */
void FUN_00dac910(CodeGen016bb0c0 *self) /* derived name */
{
    FUN_00daa450(self, self->functions.top->expressions.top);
    ScriptFunction016bb0c0 *fs = self->functions.top;
    Pending016bb0c0 *pending = fs->pending.top;
    fs->pending.pop();
    pending->~Pending016bb0c0();
}
