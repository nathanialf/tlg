/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_object00e030d0.h"

/* derived names: the handler that undoes FUN_00c027c0: the node's record,
 * when the node is in the owner's list, destroyed in its storage (its
 * Object00e030d0's destructor run: the vtable stored, +0x60 and +0x68
 * cleared); then the nodes at +0x28 and +0x30 dispatched, in that order;
 * returns 0. Handler unknown. */
int FUN_00c06190(Owner583950 *self, Node583950 *node) /* derived name */
{
    if (self->cursor.select(node)) {
        Record00c027c0 *record = reinterpret_cast<Record00c027c0 *>(self->cursor.value());
        if (record)
            record->~Record00c027c0();
    }
    self->dispatch(node->child);
    self->dispatch(node->child30);
    return 0;
}
