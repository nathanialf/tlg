/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_device_listnode00588200.h"

/* derived names: a handler: the node made the current one, its value and
 * its state byte found (nothing done for a node not in the list); in state 0
 * the value's time starts at 0, the state becomes 1 and the state of the node
 * at +0x58 is cleared; in states 0 to 2 the time advances by the owner's
 * step, the value counts one more walk and each node at +0xc8 is walked by
 * FUN_00c059a0 with an 'XFIT' owner built from this 'XAIT' one; then the node
 * at +0x58 is handed to the handler of its kind and, when it had one, a call
 * of FUN_00c09230 with the node's arguments is appended to the frame and the
 * state takes the byte the owner leaves at +0xd8 (2 when it had none). The owner's +0xd8 takes
 * the state. Returns 0. Handler unknown. */
// NONMATCHING: 239/251, 1009 of 1008 bytes in a mini (round 2130S, 2 compiles). Only the walk's two
// registers are left: the values' count is r13 and the iterator r14 in the base, the other way round here.
int FUN_00c0ec50(FrameOwnerBase583950 *self, void *arg) /* derived name */
{
    ListNode005890d0 *node = static_cast<ListNode005890d0 *>(arg);
    ListValue005890d0 *value =
        self->cursor.select(node) ? reinterpret_cast<ListValue005890d0 *>(self->currentValue()) : 0;
    u8 *state = self->selectState(node);
    if (!value)
        return 0;
    Node583950 *child = node->child;
    switch (*state) {
    case 0:
        *state = 1;
        value->time = 0.0f;
        value->frames = 0.0f;
        if (child)
            self->clearState(child);
    case 1:
    case 2:
        value->time += self->timeStep;
        value->frames = value->time * 30.0f;
        walkValues<ValueOwnerBase583950>(*self, node, ++value->walks);
        if (child && child->kind && self->handlers[child->kind]) {
            self->handlers[child->kind](self, child);
            self->frame->push(FUN_00c09230, node->arguments);
            *state = self->unknownd8;
        } else {
            *state = 2;
        }
        break;
    }
    self->unknownd8 = *state;
    return 0;
}
