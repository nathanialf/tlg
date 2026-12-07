/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_node.h"
#include "tlg_game_node585ec0.h"

/* derived names: a handler whose address FUN_00525530 takes: when the node
 * is in the owner's first list, FUN_00bde500 picks two of its children from
 * its value, and the two are dispatched, the first then the second.
 * Returns 0. Handler unknown. */
// NONMATCHING: 0x3cbaf0's class: the base keeps each child apart from its reference's
// register (r15: 0 on the null and out-of-range edges, `mov r15, r12` on every edge through the
// reference's raise and drop) and compares the index first (`cmp eax, [rbx+0x30]`); the
// build merges the child with the reference's register
int FUN_00585ec0(Owner583950 *self, Node585ec0 *node) /* derived name */
{
    const void *value = self->cursor.select(node) ? self->cursor.value() : 0;
    if (!value)
        return 0;
    int first = -1;
    int second = -1;
    FUN_00bde500(node, value, &first, &second);
    Child585ec0 *a = node->child(first).get();
    Child585ec0 *b = node->child(second).get();
    self->dispatch(reinterpret_cast<Node583950 *>(a));
    self->dispatch(reinterpret_cast<Node583950 *>(b));
    return 0;
}
