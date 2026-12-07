/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"
#include "tlg_types.h"

/* derived name: whether a jump list holds a jump whose test is not a
 * TESTSET (opcode 0x3d), so a value must be loaded for it (Lua's
 * need_value) */
static inline bool needValue(Object016bb0c0 *self, int list)
{
    for (; list != -1; list = jumpTarget(self->functions.top, list)) {
        u32 instruction = *reinterpret_cast<u32 *>(FUN_00db1e60(self, list));
        if ((instruction & 0xfe000000) != 0x7a000000)
            return true;
    }
    return false;
}

/* derived name: the current pc made a jump target (Lua's luaK_getlabel) */
static inline int getLabel(Object016bb0c0 *self)
{
    self->functions.top->lastTarget = self->functions.top->code.count;
    return self->functions.top->code.count;
}

/* derived name: a LOADBOOL (opcode 0xd) of b into register a, skipping the
 * next instruction when jump is set, at a jump target (Lua's code_label) */
static inline int codeLabel(Object016bb0c0 *self, int a, int b, int jump)
{
    getLabel(self);
    return code(self, SCRIPT_ABC(0xd, a, b, jump));
}

/* derived names: puts an expression in a given register (Lua's exp2reg):
 * the value discharged into it (FUN_00db1580), a comparison's jump joined to
 * the true list; with jumps pending on either list, the boolean loads coded
 * when a jump needs a value, then both lists patched to the end with the
 * register; the expression is then a value in the register (kind 13) */
// NONMATCHING: 867 bytes for 866, shape and order the base's (1 compile): GVN's scalar PRE (GVN.cpp:2469-2560)
// makes the address of functions.top a phi into the end block (available from the false list's loop, inserted
// into the loads' path), kept in r14; the base recomputes [self+0x7dc8] there, holds reg in r14 and the true
// load's pc in r13 (this build spills both loads' pcs). Next: what keeps that address out of the block after
// the true list's loop (two predecessors without it stop the PRE)
void FUN_00db01b0(Object016bb0c0 *self, Expression016bb0c0 *e, int reg) /* derived name */
{
    FUN_00db1580(self, e, reg);
    if (e->kind == 11)
        FUN_00dacb80(self, &e->trueJumps, e->info);
    if (e->trueJumps != e->falseJumps) {
        int loadFalse = -1;
        int loadTrue = -1;
        if (needValue(self, e->trueJumps) || needValue(self, e->falseJumps)) {
            int jump = e->kind == 11 ? -1 : codeJump(self);
            loadFalse = codeLabel(self, reg, 0, 1);
            loadTrue = codeLabel(self, reg, 1, 0);
            patchToHere(self, jump);
        }
        int end = getLabel(self);
        FUN_00db1710(self, e->falseJumps, end, reg, loadFalse);
        FUN_00db1710(self, e->trueJumps, end, reg, loadTrue);
    }
    e->falseJumps = e->trueJumps = -1;
    e->info = reg;
    e->kind = 13;
}
