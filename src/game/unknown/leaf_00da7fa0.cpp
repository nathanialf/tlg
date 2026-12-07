/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: the expression on top with its variables discharged
 * (FUN_00da7fc0, Lua's luaK_dischargevars), as a tail call; slot 75 of the
 * vtable at 0x16bb0c0 (its pointer at 0x16bb328), the vtable stored by
 * FUN_00da4250 FUN_00ddbb60 | home BytecodeReader.cpp. Method unknown. */
void FUN_00da7fa0(CodeGen016bb0c0 *self) /* derived name */
{
    FUN_00da7fc0(self, self->functions.top->expressions.top);
}
