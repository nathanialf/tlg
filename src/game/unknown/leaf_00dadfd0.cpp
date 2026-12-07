/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: slot 50 of the vtable at 0x16bb0c0, a function statement's
 * name: an entry pushed for the name (its int cleared), then the name
 * resolved into the expression on top (FUN_00da7bc0, Lua's singlevar), as a
 * tail call */
void FUN_00dadfd0(Object016bb0c0 *self, Name016bb0c0 *name) /* derived name */
{
    Entry016bb0c0 *entry = self->entries.push();
    entry->value = name;
    entry->unknown8 = 0;
    FUN_00da7bc0(self, name, self->functions.top->expressions.top);
}
