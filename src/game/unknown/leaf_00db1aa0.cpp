/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived name: the lines of a function's instructions, one to an
 * instruction, the stack that follows its code (+0x7f0 of the function;
 * tlg_game_scriptcode.h names its top at +0xc20 only) */
static inline ChunkStack<int, 256> *lines(ScriptFunction016bb0c0 *function)
{
    return reinterpret_cast<ChunkStack<int, 256> *>(function->unknown7f0);
}

/* FUN_00db1aa0: an instruction coded at a line (Lua's luaK_code): the jumps
 * pending to the next instruction are sent to it and their list emptied,
 * the instruction and its line are pushed, and the instruction's place is
 * returned. derived name */
int FUN_00db1aa0(Object016bb0c0 *self, u32 instruction, int line)
{
    ScriptFunction016bb0c0 *function = self->functions.top;
    FUN_00db1710(self, function->pendingJumps, function->code.count, 0xff, function->code.count);
    self->functions.top->pendingJumps = -1;
    const int pc = self->functions.top->code.count;
    *self->functions.top->code.free = instruction;
    self->functions.top->code.push();
    lines(self->functions.top)->push(line);
    return pc;
}
