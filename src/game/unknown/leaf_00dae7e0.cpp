/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_chunkstack.h"
#include "tlg_game_scriptcode.h"
#include "tlg_types.h"

/* derived names: leaves the block on top (Lua's leaveblock): its record
 * popped, the locals it declared ended at the current pc (removevars), their
 * upvalues closed (opcode 0x41 with the first of them) when one is captured,
 * the free registers back to the active locals and its breaks patched here.
 * Called by the slots that end a block (FUN_00dae680, FUN_00daf910,
 * FUN_00dafdc0; slots 5 and 21, FUN_00db1a90 and FUN_00daebf0, pass on to
 * it) */
void FUN_00dae7e0(Object016bb0c0 *self) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    BlockScope016bb0c0 *block = fs->scopes.top;
    fs->scopes.pop();
    int level = block->activeLocals;
    for (int i = self->functions.top->activeCount - level - 1; i >= 0; --i)
        localVariable(self->functions.top, level + i).endPc = self->functions.top->code.count;
    self->functions.top->activeCount = level;
    if (block->upvalues)
        code(self, 0x82000000 | (block->activeLocals & 0xff));
    self->functions.top->freeRegister = self->functions.top->activeCount;
    patchToHere(self, block->breaks);
}
