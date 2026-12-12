/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: codes the checks of a function's typed parameters at its
 * start: for each parameter with a declared type (not -1 or 0), opcode 0x53
 * with the structure's id for a structure (type 12), else opcode 0x52 with
 * the type, A the parameter's register; then, with the flag at +0x34 set,
 * the instruction 0x12020000 */
// NONMATCHING: 330 bytes for 340 single-unit; the two checks' arms are the base's (round 1774S: SCRIPT_ABX's
// operand order). Left: the walk's step at the end of a chunk: the base loads the next chunk into r12 itself and
// has a block of its own for no next chunk (0xdac1be: slot, chunk and the compared value zeroed, then the
// count's step), with the slot in r13 and the register in r14d; this build loads the next chunk into rax and
// zeroes slot and chunk before testing it (slot r14, chunk r13, register r12d)
void FUN_00dac170(Object016bb0c0 *self) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    if (fs->parameterTypes.top) {
        ChunkStack<Slot016bb0c0, 16>::Chunk *chunk = fs->parameterTypes.first;
        Slot016bb0c0 *slot = chunk->start;
        int reg = 0;
        while (slot) {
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
            if (slot == chunk->start + 15) {
                chunk = chunk->next;
                slot = chunk ? chunk->start : 0;
            } else {
                ++slot;
            }
            ++reg;
            if (slot == fs->parameterTypes.free) {
                slot = 0;
                chunk = 0;
            }
        }
    }
    if (self->unknown34)
        code(self, 0x12020000);
}
