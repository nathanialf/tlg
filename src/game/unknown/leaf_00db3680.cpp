/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: slot 137 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb518; the family of FUN_00daff10): FUN_00db3300 resolves the type
 * name into a type (-1 when it finds none) and a structure (null), the
 * hidden count of the loop on top of the function's loops (the 16-bit count
 * at +0xe) is raised, and FUN_00daba60 declares the target local at the
 * count before the raise (a typed local of a loop). Method unknown. */
void FUN_00db3680(CodeGen016bb0c0 *self, Name016bb0c0 *target,
                  ScriptString016bb0c0 *name) /* derived name */
{
    int type = -1;
    Structure016bb0c0 *structure = 0;
    FUN_00db3300(self, name, &type, &structure);
    u16 hidden = self->functions.top->loops.top->hidden++;
    FUN_00daba60(self, target, hidden, type, structure);
}
