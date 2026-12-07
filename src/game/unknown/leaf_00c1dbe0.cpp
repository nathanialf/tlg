/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"

/* derived names: a node with a run of children as FUN_00c1dbe0 reads it:
 * the children at +0x28, their count at +0x30 */
struct SequenceNode00c1dbe0 { /* derived name */
    u8 unknown0[0x28];
    Node583950 **children; /* +0x28 */
    unsigned count;        /* +0x30 */
};

/* derived names: the node made current, its children run one after the
 * other, the index of the one running kept in the node's storage: a node
 * not started (0) with no children ends (2), else starts (1) from its first
 * child with every child's state cleared. The running child is handed to
 * the handler of its kind: when that leaves the owner's state 3 the node
 * fails (3), 2 steps to the next child (1 is answered while there is one,
 * the node ends after its last), 0 stops it (0) and any other keeps it
 * running. The node's state ends in its byte and in the owner's +0xd8. 0
 * when the node is not in the list. FUN_00c0bcb0 runs it twice. */
// NONMATCHING: 64/185, 580 bytes against 578 (round 1326D, 3 compiles; an if chain for the switch
// was further off): the finds, the value and the handler's dispatch are the base's in order. Left:
// the switch tests 1 before 0 (the base 0 first, then `cmp ecx, 1; jne` to the store), the clear
// loop's index is widened to 64 bits with the children's pointer read once (the base keeps `inc ecx`
// with `movsxd rax, ecx` and reads +0x28 in each pass), and the answer lives in rbx, not r13
// (round 1460S: the two-if form `if (status == 0) {...; status = 1;} if (status == 1)` gives the base's
// 0-then-1 test but 589 bytes; the inner cases 0 and 3 store the loaded value through one phi, where
// the base gives 3 its own constant and tests 0 in the default's block: clusters 3, 2, 0)
int FUN_00c1dbe0(Owner583950 *self, void *arg) /* derived name */
{
    SequenceNode00c1dbe0 *node = static_cast<SequenceNode00c1dbe0 *>(arg);
    if (!self->cursor.select(node))
        return 0;
    int *index = reinterpret_cast<int *>(self->currentValue()); /* derived name */
    if (!index)
        return 0;
    Handler583950 *handlers = self->handlers;
    u8 *state = self->selectState(node);
    int status = *state;
    int answered = 0;
    switch (status) {
    case 0: /* not started */
        if (node->count == 0) {
            status = 2;
            break;
        }
        *index = 0;
        for (int i = 0; i < node->count; ++i)
            self->clearState(node->children[i]);
        /* fall through */
    case 1: { /* running */
        status = 0;
        Node583950 *child = node->children[*index];
        if (child && child->kind) {
            Handler583950 handler = handlers[child->kind];
            if (handler) {
                handler(self, child);
                switch (self->unknownd8) {
                case 3:
                    status = 3;
                    break;
                case 2:
                    ++*index;
                    if (*index == node->count) {
                        status = 2;
                    } else {
                        status = 1;
                        answered = 1;
                    }
                    break;
                case 0:
                    status = 0;
                    break;
                default:
                    status = 1;
                    break;
                }
            }
        }
        break;
    }
    }
    *state = status;
    self->unknownd8 = status;
    return answered;
}
