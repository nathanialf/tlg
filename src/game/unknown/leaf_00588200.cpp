/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_device_listnode00588200.h"

/* derived names: a handler of the table at +0x9a0 of FUN_00525530's object
 * (kind 32): when its node is in the list, the node's state 0 becomes 1 and
 * the state of the node at +0x28 is reset; in state 0 or 1 the node is
 * given to FUN_00c0c640 with the owner's +0x100, its value counts one more
 * walk, and each node at +0x60 is walked by FUN_00c059a0 with an 'XFIT'
 * owner built from this 'XAIT' one (the handlers at +0x158, else the
 * default table FUN_00525530 also gives the table at +0x42a0); then the node
 * at +0x28 is dispatched. Returns 0. Handler unknown. The state of the node
 * at +0x28 is cleared by Owner583950::clearState: the current index is put
 * back only when the node is found (the base's `je` past the restore). */
int FUN_00588200(FrameOwner583950 *self, void *arg) /* derived name */
{
    ListNode588200 *node = static_cast<ListNode588200 *>(arg);
    Node583950 *child = node->child;
    unsigned found;
    if (!self->find(node, found))
        return 0;
    self->cursor.current = found;
    int *value = reinterpret_cast<int *>(self->currentValue());
    if (!value)
        return 0;
    u8 *state = self->selectState(node);
    switch (*state) {
    case 0: {
        *state = 1;
        self->clearState(child);
    }
    case 1:
        FUN_00c0c640(node, self->unknown100);
        walkValues<ValueOwner583950>(*self, node, ++*value);
        break;
    }
    self->dispatch(child);
    return 0;
}
