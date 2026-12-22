/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: codes the checks of a function's typed parameters at its
 * start: for each parameter with a declared type (not -1 or 0), opcode 0x53
 * with the structure's id for a structure (type 12), else opcode 0x52 with
 * the type, A the parameter's register; then, with the flag at +0x34 set,
 * the instruction 0x12020000 */
void FUN_00dac170(Object016bb0c0 *self) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    int reg = 0;
    for (ChunkStack<Slot016bb0c0, 16>::Iterator it = fs->parameterTypes.begin();
         Slot016bb0c0 *slot = it.get();) {
        switch (slot->type) {
        case -1:
        case 0:
            break;
        case 12:
            codeABx(self, 0x53, reg, slot->structure->id);
            break;
        default:
            codeABx(self, 0x52, reg, slot->type);
            break;
        }
        Slot016bb0c0 *next = it.next();
        ++reg;
        if (next == it.end())
            it.clear();
    }
    if (self->unknown34)
        code(self, 0x12020000);
}
