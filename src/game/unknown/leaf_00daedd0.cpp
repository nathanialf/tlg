/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: slot 39 of the vtable at 0x16bb0c0 (the vtable of
 * FUN_00daf400's object): declares the name an untyped local of the loop on
 * top of the function's loops (FUN_00daba60 with the loop's hidden count,
 * the 16-bit count at +0xe, taken then raised, type -1 and no structure),
 * as a tail call. Method unknown. */
void FUN_00daedd0(CodeGen016bb0c0 *self, Name016bb0c0 *name) /* derived name */
{
    Loop016bb0c0 *loop = self->functions.top->loops.top;
    FUN_00daba60(self, name, loop->hidden++, -1, 0);
}
