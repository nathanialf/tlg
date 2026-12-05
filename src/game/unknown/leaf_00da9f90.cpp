/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: stores a table constructor's pending list items (Lua's
 * luaK_setlist): SETLIST (opcode 64) with the count of flushes of 50 in C,
 * or in an extra instruction (opcode 76) when C cannot hold it; the free
 * register is then the one after the table */
void FUN_00da9f90(CodeGen016bb0c0 *self, int base, u32 items, int toStore) /* derived name */
{
    u32 c = (items - 1) / 50 + 1;
    int b = toStore == -1 ? 0 : toStore;
    if (c <= 0x1ff) {
        code(self, SCRIPT_ABC(64, base, b, c));
    } else {
        if (c >= 0x1ffff)
            self->lexer->error("Attempt to initialize a table with too many array literals. "
                               "Please split into multiple statements.");
        code(self, SCRIPT_ABC(64, base, b, 0));
        code(self, SCRIPT_ABX(76, 0, c));
    }
    self->functions.top->freeRegister = base + 1;
}
