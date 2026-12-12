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
// NONMATCHING: 698 bytes for 694 in the mini with leaf_013bdae0.cpp and leaf_00da4750.cpp (the pop a call
// there; single-unit the pop is inlined; EQUAL there with round 1778S's chunk-stack iterator, taken back: see
// FUN_00dac170's note). Round 1776S (1 compile): the upvalue's instruction coded in two
// arms (A 1 or 2) gives the base's `or ebx, 0x98000001` / `or ebx, 0x98000002` on a branch with the shared
// tail after it (0xdac6b0). Left: the upvalues' walk only, FUN_00dac170's class (its note has the
// mechanism: a third phi at the join after the chunk's step, the next element in a second variable of
// another pointer type compared with the next free one: `mov rax, r14` 0xdac713, the three zeros 0xdac71b),
// and with it the function state kept in r13 and the chunk in r15 (here a copy of the state in r15)
void FUN_00dac4d0(Object016bb0c0 *self) /* derived name */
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
            if (upvalue->local)
                codeABx(self, 76, 1, upvalue->index);
            else
                codeABx(self, 76, 2, upvalue->index);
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
