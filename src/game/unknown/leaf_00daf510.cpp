/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: slot 23 of the vtable at 0x16bb0c0, a for loop's body
 * begun after its "do" (Lua's forbody): a FORPREP (opcode 0x3e) of the
 * loop's base register with no target for a numeric loop, else a jump,
 * kept as the loop's start; a block entered, the loop's variables made
 * active and their registers reserved; then each variable with a declared
 * type checked when the code runs (opcode 0x53 with the structure's id for
 * a structure, else 0x52 with the type), the last variable first */
void FUN_00daf510(Object016bb0c0 *self) /* derived name */
{
    Loop016bb0c0 *loop = self->functions.top->loops.top;
    int prep;
    if (loop->unknown10)
        prep = codeABx(self, 0x3e, loop->unknownc, 0xfffe);
    else
        prep = codeJump(self);
    loop->start = prep;
    enterBlock(self, 0);
    activateLocals(self, loop->hidden);
    reserveRegisters(self, loop->hidden);
    ScriptFunction016bb0c0 *fs = self->functions.top;
    u32 reg = fs->activeCount;
    for (u64 i = 0; i < loop->hidden; ++i) {
        Slot016bb0c0 &slot = fs->parameterTypes.at(--reg);
        switch (slot.type) {
        case -1:
        case 0:
            break;
        case 12:
            codeABx(self, 0x53, reg, slot.structure->id);
            break;
        default:
            codeABx(self, 0x52, reg, slot.type);
            break;
        }
    }
}
