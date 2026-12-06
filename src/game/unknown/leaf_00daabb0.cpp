/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: slot 119 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb488; the family of FUN_00da5be0, slot 132, home BytecodeReader.cpp):
 * the expression on top of the function's stack is popped as the key and
 * the one under it indexed by it (FUN_00da88a0, Lua's luaK_indexed), a
 * tail call */
void FUN_00daabb0(CodeGen016bb0c0 *self) /* derived name */
{
    Expression016bb0c0 *key = self->functions.top->expressions.top;
    self->functions.top->expressions.pop();
    FUN_00da88a0(self, self->functions.top->expressions.top, key);
}
