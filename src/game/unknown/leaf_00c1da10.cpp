/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"

/* derived names: the node made current, its child at +0x30 run while the
 * node's state byte says it is running: a node not started (0) starts (1)
 * with its child's state cleared; the child is handed to the handler of its
 * kind, and when that leaves the owner's state 2 or 3 the child's state is
 * cleared again and 1 is answered, when it leaves 0 the node stops (0). The
 * node's state ends in its byte and in the owner's +0xd8. 0 when the node is
 * not in the list. FUN_00c0bc10 runs it twice. */
int FUN_00c1da10(Owner583950 *self, void *arg) /* derived name */
{
    Node583950 *node = static_cast<Node583950 *>(arg);
    Handler583950 *handlers = self->handlers;
    if (!self->cursor.select(node))
        return 0;
    u8 *state = self->currentState();
    Node583950 *child = node->child30;
    int status = *state;
    int answered = 0;
    switch (status) {
    case 0: /* not started */
        status = 1;
        if (child)
            self->clearState(child);
        /* fall through */
    case 1: /* running */
        if (child && child->kind) {
            Handler583950 handler = handlers[child->kind];
            if (handler) {
                handler(self, child);
                switch (self->unknownd8) {
                case 2:
                case 3:
                    self->clearState(child);
                    answered = 1;
                    break;
                case 0:
                    status = 0;
                    break;
                }
            }
        }
        break;
    }
    *state = status;
    self->unknownd8 = status;
    return answered;
}
