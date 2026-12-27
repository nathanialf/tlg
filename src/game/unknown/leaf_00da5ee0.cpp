/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

// NONMATCHING: 732 bytes of 732, 151/153: two stores exchanged: the base sets the value's structure and
// then its type (0xda5f5d, 0xda5f65, initExpression()'s order); the constructor sets the type first
/* derived name: ends an assignment's target: unless the int at +0x7de0 is
 * set, the value in the last register (typed as the pending records' slot on
 * top) is stored into the target on top (FUN_00da61c0) and that slot
 * popped; then the target is popped and, when asked (1), the pending
 * records on top are destroyed and popped */
void FUN_00da5ee0(Object016bb0c0 *self, int popPending) /* derived name */
{
    if (!self->unknown7de0) {
        Expression016bb0c0 value(13, self->functions.top->freeRegister - 1, -1);
        Pending016bb0c0 *pending = self->functions.top->pending.top;
        value.type = pending->first.top->type;
        value.structure = pending->first.top->structure;
        FUN_00da61c0(self, self->functions.top->targets.top, &value);
        pending->first.pop();
    }
    self->unknown7de0 = 0;
    self->functions.top->targets.pop();
    if (popPending == 1) {
        Pending016bb0c0 *pending = self->functions.top->pending.top;
        self->functions.top->pending.pop();
        pending->~Pending016bb0c0();
    }
}
