/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: the slot at 0x16bb288 (in the table at 0x16bb0c0, beside
 * FUN_00dabe70 at 0x16bb290): declares the name an untyped parameter
 * (FUN_00daba60 with the function's parameter count, type -1 and no
 * structure), the count raised after. Method unknown. */
void FUN_00daba20(CodeGen016bb0c0 *self, Name016bb0c0 *name) /* derived name */
{
    FUN_00daba60(self, name, self->functions.top->parameterCount, -1, 0);
    ++self->functions.top->parameterCount;
}
