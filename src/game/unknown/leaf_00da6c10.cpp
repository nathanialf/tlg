/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: Lua's check_conflict: every target of the assignment
 * already pushed, the last first, that indexes with the local v (kind 9 by
 * its info, kind 10 by its info or its key) is made to use the next free
 * register instead, and when one did the local is copied there (MOVE,
 * opcode 7) and the register taken */
static inline void checkConflict(Object016bb0c0 *self, Expression016bb0c0 *v)
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    u32 extra = fs->freeRegister;
    int conflict = 0;
    ChunkStack<Expression016bb0c0, 4>::BackIterator it = fs->targets.last();
    while (Expression016bb0c0 *target = it.get()) {
        if (target->kind == 10) {
            if (target->info == v->info) {
                target->info = extra;
                conflict = 1;
            }
            if (target->aux == v->info) {
                target->aux = extra;
                conflict = 1;
            }
        } else if (target->kind == 9) {
            if (target->info == v->info) {
                target->info = extra;
                conflict = 1;
            }
        }
        it = fs->targets.previous(it);
    }
    if (conflict) {
        codeABC(self, 7, extra, v->info, 0);
        reserveRegisters(self, 1);
    }
}

/* derived names: the variable on top of the expressions checked against the
 * assignment's targets when it is a local (kind 6), then pushed on the
 * targets and popped from the expressions */
// NONMATCHING: 673 bytes for 659, 19 of 148 (a mini, round 2760E, 1 compile). The walk is one loop with the
// step at its top and the pop is reached by a jump, as in the base (0xda6c90, 0xda6e9e). Left: the function's
// record in rcx, the base has it in r15 (0xda6c1d), and its free register read ahead of the chunk (0xda6c52);
// the conflict and the kinds in edi and esi exchanged (0xda6c8b); the chunk's 0x150 in r8 ahead of the loop
// (0xda6cea)
void FUN_00da6c10(Object016bb0c0 *self) /* derived name */
{
    Expression016bb0c0 *v = self->functions.top->expressions.top;
    if (v->kind == 6)
        checkConflict(self, v);
    self->functions.top->targets.push(*v);
    self->functions.top->expressions.pop();
}
