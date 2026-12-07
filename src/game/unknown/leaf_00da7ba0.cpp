/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: slot 76 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb330), a name used as a variable: the name resolved into the
 * expression on top (FUN_00da7bc0, Lua's singlevar), as a tail call */
void FUN_00da7ba0(Object016bb0c0 *self, Name016bb0c0 *name) /* derived name */
{
    FUN_00da7bc0(self, name, self->functions.top->expressions.top);
}
