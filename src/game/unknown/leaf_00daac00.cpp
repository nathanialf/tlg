/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: the key of a record field of the table constructor read
 * (Lua's recfield before its '='): one more hash item, the key kept as a
 * register or constant and as an expression, checked against the
 * constructor's structure, and the key's expression cleared */
void FUN_00daac00(CodeGen016bb0c0 *self) /* derived name */
{
    ++self->constructors.top->hashItems;
    self->constructors.top->keyRK = FUN_00daadc0(self, self->functions.top->expressions.top);
    self->constructors.top->key = *self->functions.top->expressions.top;
    TypeResult016bb0c0 result;
    FUN_00daaed0(self, self->constructors.top->structure, self->functions.top->expressions.top,
                 Expression016bb0c0(0, 0, -1), &result);
    self->functions.top->expressions.top->kind = 0;
}
