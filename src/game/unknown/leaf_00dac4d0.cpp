/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"
#include "tlg_hks.h"
#include <new>

/* derived names: closes a function compiled inside another (as Lua's
 * close_func with pushclosure after it): its end coded (FUN_00da47f0),
 * what it left at +0x8 added to the enclosing function's closed
 * functions, the function popped, the closure coded (opcode 66, Bx the
 * index of the closed function) into the expression on top of the
 * enclosing function, each upvalue coded after it (opcode 76, A 1 for a
 * local of the enclosing function, else 2, Bx its index), the table it
 * pushed popped from the script state and its state destroyed */
// NONMATCHING: the upvalues' walk (95/159, 676 bytes for 694): the base compares a second copy of the next
// element with the next free one (`mov rax, r14; cmp rax, [r13+0xf48]`, the walk of FUN_00da4250 and
// FUN_00db4280) and keeps the A of 1 or 2 as two `or`s on a branch, where this build selects it
void FUN_00dac4d0(CodeGen016bb0c0 *self) /* derived name */
{
    FUN_00da47f0(self);
    ScriptFunction016bb0c0 *fs = self->functions.top;
    ScriptFunction016bb0c0 &parent = self->functions.at(self->functions.count - 2);
    parent.protos.push(fs->unknown8);
    self->functions.pop();
    Expression016bb0c0 *e = self->functions.top->expressions.top;
    new (e) Expression016bb0c0(12, codeABx(self, 66, 0, parent.protos.count - 1), 9);
    if (fs->upvalues.top) {
        ChunkStack<Upvalue016bb0c0, 8>::Chunk *chunk = fs->upvalues.first;
        Upvalue016bb0c0 *upvalue = chunk->start;
        while (upvalue) {
            codeABx(self, 76, upvalue->local ? 1 : 2, upvalue->index);
            if (upvalue == chunk->start + 7) {
                chunk = chunk->next;
                upvalue = chunk ? chunk->start : 0;
            } else
                ++upvalue;
            if (upvalue == fs->upvalues.free) {
                upvalue = 0;
                chunk = 0;
            }
        }
    }
    hksi_lua_pop(fs->state, 1);
    FUN_00da3790(fs);
}
