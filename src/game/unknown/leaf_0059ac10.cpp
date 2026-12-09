/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"

/* derived names: the node FUN_0059ac10 is given: its children at +0x28 */
struct ChildrenNode59ac10 /* derived name */
{
    u8 unknown0[0x28];
    Node583950 **children; /* +0x28 */
    unsigned count;        /* +0x30 */
};

/* derived names: one step of a node that runs its children one after the
 * other (FUN_0059ab60 repeats it while it answers 1): the node's state byte
 * and, as its value, the index of the child that runs. State 0: a node
 * without children ends in 2 at once, else the index is 0, the children's
 * state bytes are cleared and the node runs as in state 1. States 1 and 2:
 * the child of the index is handed to the handler of its kind and the
 * owner's +0xd8 it leaves is read: 0 (or a child not handed on) ends the
 * node in 0, 1 and 3 become the node's state, 2 moves the index on: the node
 * ends in 2 after the last child, else the step answers 1. The state is kept
 * in the byte and at the owner's +0xd8. */
// NONMATCHING: FUN_0059ac10 (round 1699E, 5 compiles + 1 diagnostic): 571 bytes for 571, 123/165,
// every block the base's. Left: the state stored at the end. The base holds it in eax, a value of
// its own beside the node's state in r12d: `mov eax, 2` for a node without children (0x59acd3), the
// child's result as loaded for 1 and 3 (the table's entries jump straight to the store), `xor eax,
// eax` for 0, `mov eax, r12d` on the two other ways in (0x59ade4, 0x59ae28), and the arm of the
// child's result 2 lies before the store (0x59ae0b) and falls into it. The build joins the stored
// value with the node's state (r12d throughout, `mov r12d, eax` on a block of its own for 1 and 3,
// the arm of 2 after the return). FUN_0059a480 (leaf_0059a480.cpp) has the same residual. Found on
// the way: the state byte is read BEFORE the value's offset is looked up (the read of a null state
// is then threaded into the arm of an index past the list's end: `cmp edx, [rcx + 8]; jae` to `ud2;
// ud2` at 0x59ac88, and the state's address stays `[rdi + r9]`; read after it there is no trap and
// the address is one register, 526 bytes); the children are a plain pointer and count (the index
// sign-extended, `movsxd rax, [rdx + r13]`) walked by pointer to an end taken once.
int FUN_0059ac10(Owner583950 *self, void *arg) /* derived name */
{
    ChildrenNode59ac10 *node = static_cast<ChildrenNode59ac10 *>(arg);
    Handler583950 *table = self->handlers;
    if (!self->cursor.select(node))
        return 0;
    u8 *state = self->cursor.state();
    int next = *state;
    int *index = reinterpret_cast<int *>(self->cursor.value());
    int again = 0;
    switch (next) {
    case 0:
        if (node->count == 0) {
            next = 2;
            break;
        }
        *index = 0;
        next = 1;
        for (Node583950 **it = node->children, **end = it + node->count; it != end; ++it)
            self->clearState(*it);
    case 1:
    case 2: {
        Node583950 *child = node->children[*index];
        int childResult = 0;
        if (child && child->kind) {
            Handler583950 handler = table[child->kind];
            if (handler) {
                handler(self, child);
                childResult = self->unknownd8;
            }
        }
        switch (childResult) {
        case 0:
            next = 0;
            break;
        case 1:
        case 3:
            next = childResult;
            break;
        case 2:
            if (++*index == (int)node->count)
                next = 2;
            else
                again = 1;
            break;
        }
        break;
    }
    }
    *state = next;
    self->unknownd8 = next;
    return again;
}
