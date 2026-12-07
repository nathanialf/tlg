/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_scriptcode.h"

/* derived names: slot 62 of the vtable at 0x16bb0c0, a local function's
 * name (Lua's localfunc before the body): an entry pushed for the name, the
 * name declared a local of type 9 (a function), an expression of the local
 * (kind 6) in the next free register pushed and the register reserved, the
 * local made active, then an expression pushed for the body */
void FUN_00dad970(Object016bb0c0 *self, Name016bb0c0 *name) /* derived name */
{
    Entry016bb0c0 *entry = self->entries.push();
    entry->value = name;
    entry->unknown8 = 0;
    FUN_00daba60(self, name, 0, 9, 0);
    new (self->functions.top->expressions.push())
        Expression016bb0c0(6, self->functions.top->freeRegister, 9);
    reserveRegisters(self, 1);
    activateLocals(self, 1);
    self->functions.top->expressions.push();
}
