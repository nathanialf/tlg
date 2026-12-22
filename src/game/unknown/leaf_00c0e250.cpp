/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_device_listnode00588200.h"

/* derived names: FUN_00588200's body (leaf_00588200.cpp) under an 'XAIT'
 * owner without the machine at +0x1b0: the 'XFIT' owner it builds ends at
 * +0x120. FUN_005269a0 takes its address, FUN_00c0e240 calls it. Returns 0.
 * Handler unknown. */
int FUN_00c0e250(FrameOwnerBase583950 *self, void *arg) /* derived name */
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
        walkValues<ValueOwnerBase583950>(*self, node, ++*value);
        break;
    }
    self->dispatch(child);
    return 0;
}
