/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived name: the target before another in the stack of targets, the
 * last of the chunk before when it is a chunk's first, none past the first
 * (as leaf_00dacb80.cpp's previousScope) */
static inline void previousTarget(ChunkStack<Expression016bb0c0, 4>::Chunk *&chunk,
                                  Expression016bb0c0 *&target)
{
    if (target == chunk->start) {
        chunk = chunk->prev;
        target = chunk ? chunk->start + 3 : 0;
    } else {
        --target;
    }
}

/* derived names: Lua's check_conflict: every target of the assignment
 * already pushed, the last first, that indexes with the local v (kind 9 by
 * its info, kind 10 by its info or its key) is made to use the next free
 * register instead, and when one did the local is copied there (MOVE,
 * opcode 7) and the register taken */
static inline void checkConflict(Object016bb0c0 *self, Expression016bb0c0 *v)
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    Expression016bb0c0 *target = fs->targets.top ? fs->targets.free : 0;
    ChunkStack<Expression016bb0c0, 4>::Chunk *chunk = fs->targets.current;
    u32 extra = fs->freeRegister;
    if (target)
        previousTarget(chunk, target);
    int conflict = 0;
    while (target) {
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
        previousTarget(chunk, target);
    }
    if (conflict) {
        codeABC(self, 7, extra, v->info, 0);
        reserveRegisters(self, 1);
    }
}

/* derived names: the variable on top of the expressions checked against the
 * assignment's targets when it is a local (kind 6), then pushed on the
 * targets and popped from the expressions */
// NONMATCHING: module-only (the expressions' pop); mini 18/150, 681 vs 659 bytes (round 1784S, 2 compiles:
// before, 640 bytes with the walk tested at its top). The walk as the base's: the first step before the
// loop and the step at its end (previousTarget), the free register read before the first step: the head to
// 0xda6c8b is the base's instruction for instruction. Left: in the loop LSR keeps the target 0x70 ahead
// (`add rcx, 0x70`, the fields at -0x70) and hoists the chunk's 0x150 into r8 where the base steps the
// target before the body and has `mov edx, 0x150` in both copies; the conflict's copy (0xda6d00) not
// re-read since. Kind 10's arm is written first: its block follows the switch the chain becomes and the
// lowering moves that case last, so 9 is tested first as in the base (0xda6c96; round 1786S, 1 compile)
void FUN_00da6c10(Object016bb0c0 *self) /* derived name */
{
    Expression016bb0c0 *v = self->functions.top->expressions.top;
    if (v->kind == 6)
        checkConflict(self, v);
    self->functions.top->targets.push(*v);
    self->functions.top->expressions.pop();
}
