/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: Lua's check_conflict: every target of the assignment
 * already pushed, the last first, that indexes with the local v (kind 9 by
 * its info, kind 10 by its info or its key) is made to use the next free
 * register instead, and when one did the local is copied there (MOVE,
 * opcode 7) and the register taken */
static inline void checkConflict(CodeGen016bb0c0 *self, Expression016bb0c0 *v)
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    if (!fs->targets.top)
        return;
    Expression016bb0c0 *target = fs->targets.free;
    if (!target)
        return;
    ChunkStack<Expression016bb0c0, 4>::Chunk *chunk = fs->targets.current;
    u32 extra = fs->freeRegister;
    int conflict = 0;
    for (;;) {
        if (target == chunk->start) {
            chunk = chunk->prev;
            if (!chunk)
                break;
            target = chunk->start + 3;
        } else
            --target;
        if (target->kind == 9) {
            if (target->info == v->info) {
                target->info = extra;
                conflict = 1;
            }
        } else if (target->kind == 10) {
            if (target->info == v->info) {
                target->info = extra;
                conflict = 1;
            }
            if (target->aux == v->info) {
                target->aux = extra;
                conflict = 1;
            }
        }
    }
    if (conflict) {
        code(self, (7u << 25) | ((v->info << 17) & 0x1fe0000) | (extra & 0xff));
        reserveRegisters(self, 1);
    }
}

/* derived names: the variable on top of the expressions checked against the
 * assignment's targets when it is a local (kind 6), then pushed on the
 * targets and popped from the expressions */
// NONMATCHING: module-only (the expressions' pop); mini 9/148, 636 vs 659 bytes: the base keeps the
// function on top in a register for the path that skips the walk (the reload after the walk is a single
// block, GVN's load PRE), and its walk is rotated, the step back duplicated before the body with the
// `mov edx, 0x150` in both copies (as FUN_00db1c80's walk); ours reloads on every path and tests at the top
void FUN_00da6c10(CodeGen016bb0c0 *self) /* derived name */
{
    Expression016bb0c0 *v = self->functions.top->expressions.top;
    if (v->kind == 6)
        checkConflict(self, v);
    self->functions.top->targets.push(*v);
    self->functions.top->expressions.pop();
}
