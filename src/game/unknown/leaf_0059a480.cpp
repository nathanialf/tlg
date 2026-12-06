/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"

/* derived names: a handler running the node held at +0x30 of a node found
 * in the owner's list: in the state 0 the child's state is cleared and the
 * node's state becomes 1 (a node without a child stops there), in the
 * states 1 and 2 the child is dispatched; the state the child leaves at
 * +0xd8 decides: 0 or 1 becomes the node's state, 2 or 3 clears the
 * child's state and runs it again (11 runs at most), any other keeps the
 * node's. The owner's +0xd8 becomes the node's state. Returns 0. Handler
 * unknown. */
// NONMATCHING: 144/153, size equal: the node's state stored at the end is a phi the base holds in
// eax (the left state's arm 0 or 1 jumps straight to the store, `cmp eax, 2; jb`, every other
// path through `mov eax, ecx`), the build in ecx (`jae` to the store, `mov ecx, eax` on the left
// state's arm); an if form of the left state's test gives cmov instead (round 981B)
int FUN_0059a480(Owner583950 *self, Node583950 *node) /* derived name */
{
    for (unsigned run = 0; run < 11; ++run) {
        Handler583950 *table = self->handlers;
        if (!self->cursor.select(node))
            return 0;
        u8 *state = self->cursor.state();
        Node583950 *child = node->child30;
        int next = *state;
        switch (next) {
        case 0:
            next = 1;
            if (!child)
                break;
            self->clearState(child);
        case 1:
        case 2:
            if (child && child->kind) {
                Handler583950 handler = table[child->kind];
                if (handler) {
                    handler(self, child);
                    switch (self->unknownd8) {
                    case 0:
                    case 1:
                        next = self->unknownd8;
                        break;
                    case 2:
                    case 3:
                        self->clearState(child);
                        *state = next;
                        self->unknownd8 = next;
                        continue;
                    }
                }
            }
            break;
        }
        *state = next;
        self->unknownd8 = next;
        return 0;
    }
    return 0;
}
