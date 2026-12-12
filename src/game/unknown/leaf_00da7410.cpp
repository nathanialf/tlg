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
    pending->second.pop();
}

/* derived names: adjusts the values of an assignment to its variables (Lua's
 * adjust_assign): an open last value (a call, kind 14, or varargs, kind 15)
 * made to give the values missing (FUN_00db0a00) and registers taken for
 * them, each checked against its declared type when the pending record on
 * top is active; else the last value put in the next register and checked
 * (FUN_00da9860), and the variables left over given registers set to nil
 * (FUN_00db0cc0); returns whether they were */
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
