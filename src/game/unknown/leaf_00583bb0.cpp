/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"

/* derived names: a handler whose address FUN_00525530 takes (lea at
 * 0x5257cf): makes its argument the owner's current node
 * (Owner583950::selectState) and starts the node's state byte: 0 becomes 1,
 * and a state of 1 is copied to the owner's +0xd8 unless bit 0 of the
 * node's flags is set; returns 0. Handler unknown. */
// NONMATCHING: 30 of 45, 136 of 136 bytes, with -g too: every instruction in its place, four registers
// turned round (base: first items rax, index rcx, count edx, second items rdx; here rcx, rdx, eax,
// rax). The allocator queues ranges by size: the index (798 slots) goes ahead of the state's pointer
// (794) here, and the base's registers are those of the state ahead: one slot index more in its
// range, or one less in the index's, by a copy that leaves no instruction.
int FUN_00583bb0(Owner583950 *self, StateNode583950 *node) /* derived name */
{
    u8 *state = self->selectState(node);
    switch (*state) {
    case 0:
        *state = 1;
    case 1:
        if (!(node->flags & 1))
            self->unknownd8 = *state;
        break;
    }
    return 0;
}
