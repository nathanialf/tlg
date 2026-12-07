/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* the pops kept as functions of their own (leaf_013bde50.cpp, leaf_013bdca0.cpp) */
extern template void ChunkStack<Slot016bb0c0, 4>::pop();
extern template void ChunkStack<Expression016bb0c0, 8>::pop();

/* derived names: slot 128 of the vtable at 0x16bb0c0, the end of an
 * assignment's values (Lua's restassign after explist1): as many values as
 * variables, the last made one value and stored into the last variable
 * (the target then stored, unknown7de0 set); else the values adjusted to
 * the variables (FUN_00da7410, which answers whether the last value is
 * open), the last value's declared type recorded in the pending record, the
 * extra values' registers and records dropped, or a record for each
 * variable left over (of no type when the last value was open, else none);
 * then the expression on top popped */
void FUN_00da7010(Object016bb0c0 *self, int count) /* derived name */
{
    self->unknown7de0 = 0;
    u32 variables = self->functions.top->targets.count;
    if (variables == (u32)count) {
        FUN_00da77f0(self, self->functions.top->expressions.top);
        FUN_00da61c0(self, self->functions.top->targets.top, self->functions.top->expressions.top);
        self->unknown7de0 = 1;
    } else {
        Pending016bb0c0 *pending = self->functions.top->pending.top;
        int open = FUN_00da7410(self, variables, count);
        Expression016bb0c0 *e = self->functions.top->expressions.top;
        if (e->type == 12)
            pending->first.push(Slot016bb0c0(12, e->structure, 1));
        else if (e->type != -1)
            pending->first.push(Slot016bb0c0(e->type, 0, 1));
        else
            pending->first.push(Slot016bb0c0(-1, 0, 0));
        if (variables < (u32)count) {
            u32 extra = count - variables;
            self->functions.top->freeRegister -= extra;
            for (u32 i = 0; i < extra; ++i)
                pending->first.pop();
        } else if (open) {
            for (u32 i = 0; i < variables - count; ++i)
                pending->first.push(Slot016bb0c0(0, 0, 1));
        } else {
            for (u32 i = 0; i < variables - count; ++i)
                pending->first.push(Slot016bb0c0(-1, 0, 0));
        }
    }
    self->functions.top->expressions.pop();
}
