/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: slot 103 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb408; the family of FUN_00da8f40, slot 102): the expression on top
 * (read before the call) made a string constant, as Lua's codestring: the
 * string found or added in the function's constants (FUN_00da9130, the
 * value stored before the type, as setsvalue) and the expression set to
 * kind 4 with the constant's index and type 4. Method unknown. */
void FUN_00da8f90(CodeGen016bb0c0 *self, ScriptString016bb0c0 *string) /* derived name */
{
    Expression016bb0c0 *e = self->functions.top->expressions.top;
    Constant016bb0c0 constant;
    constant.object = string;
    constant.type = 4;
    initExpression(e, 4, FUN_00da9130(self, &constant), 4);
}
