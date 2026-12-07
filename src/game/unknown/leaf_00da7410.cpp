/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* the pop kept as a function of its own (leaf_013bde50.cpp) */
extern template void ChunkStack<Slot016bb0c0, 4>::pop();

/* derived name: checks the value in a register against the declared type
 * popped from the second stack of a pending record: a type other than
 * none (-1 or 0) is checked when the code runs (opcode 0x53 with the
 * structure's id for a structure, else 0x52 with the type) */
static inline void checkValue(Object016bb0c0 *self, Pending016bb0c0 *pending, u32 reg)
{
    Slot016bb0c0 *slot = pending->second.top;
    int type = slot->type;
    if (type != -1 && type != 0) {
        if (type == 12)
            codeABx(self, 0x53, reg, slot->structure->id);
        else
            codeABx(self, 0x52, reg, type);
    }
    pending->second.pop();
}

/* derived names: adjusts the values of an assignment to its variables (Lua's
 * adjust_assign): an open last value (a call, kind 14, or varargs, kind 15)
 * made to give the values missing (FUN_00db0a00) and registers taken for
 * them, each checked against its declared type when the pending record on
 * top is active; else the last value put in the next register and checked
 * (FUN_00da9860), and the variables left over given registers set to nil
 * (FUN_00db0cc0); returns whether they were */
// NONMATCHING: 223 instructions for 240 single-unit (3 compiles): the paths, the return in ebx and the
// typed values' registers are the base's; residual: the base keeps a call of the reporter's line() in each
// arm of a type check (the 0x53 word spilled as a dword, the 0x52 one as a qword, so the arms' tails differ
// and only the FUN_00db1aa0 call is shared) where this build merges the arms from the line() call on; the
// expression and the pending record are spilled ([rbp-0x38], [rbp-0x30]) with self moved between rbx, r14
// and r12; next lead: what makes the 0x52 word a 64-bit value (its type read as a wider integer)
int FUN_00da7410(Object016bb0c0 *self, int variables, int values)
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    Expression016bb0c0 *e = fs->expressions.top;
    int kind = e->kind;
    int extra = variables - values;
    int filled = 0;
    if (kind == 14 || kind == 15) {
        if (++extra < 0)
            extra = 0;
        Pending016bb0c0 *pending = fs->pending.top;
        if (!pending->unknowna8) {
            FUN_00db0a00(self, e, extra);
            if (extra > 1)
                reserveRegisters(self, extra - 1);
        } else {
            checkValue(self, pending, fs->freeRegister - (kind != 15));
            u32 reg = self->functions.top->freeRegister - (kind != 15);
            FUN_00db0a00(self, e, extra);
            if (extra > 1) {
                u32 more = extra - 1;
                for (u32 i = 0; i < more; ++i)
                    checkValue(self, pending, reg + 1 + i);
                reserveRegisters(self, more);
            }
        }
    } else {
        if (kind != 0) {
            toNextRegister(self, e);
            FUN_00da9860(self, e);
        }
        if (extra > 0) {
            FUN_00db0cc0(self, reserveRegisters(self, extra), extra);
            filled = 1;
        }
    }
    return filled;
}
