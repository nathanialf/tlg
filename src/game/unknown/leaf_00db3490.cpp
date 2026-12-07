/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: slot 138 of the vtable at 0x16bb0c0 (its pointer at
 * 0x16bb520, beside FUN_00db3680, slot 137): FUN_00db3300 resolves the type
 * name into a type (-1 when it finds none) and a structure (null), and
 * FUN_00daba60 declares the target local at the function's parameter count,
 * which is raised after (a typed parameter). Method unknown. */
void FUN_00db3490(CodeGen016bb0c0 *self, Name016bb0c0 *target,
                  ScriptString016bb0c0 *name) /* derived name */
{
    int type = -1;
    Structure016bb0c0 *structure = 0;
    FUN_00db3300(self, name, &type, &structure);
    FUN_00daba60(self, target, self->functions.top->parameterCount, type, structure);
    self->functions.top->parameterCount++;
}
