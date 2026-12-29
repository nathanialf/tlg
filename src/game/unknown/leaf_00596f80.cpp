/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_record00596ba0.h"

/* derived names: a handler of the same table as FUN_00596ba0 and
 * FUN_00596d20 (its address is taken at 0x527c6f): the node is made the current one of the owner's two lists,
 * its state byte copied from the first to the second, and the first list's
 * record copied over the second's. Returns 0. Handler unknown. */
int FUN_00596f80(FrameOwner583950 *self, Node583950 *node) /* derived name */
{
    Record596ba0 *from =
        self->cursor.select(node) ? reinterpret_cast<Record596ba0 *>(self->cursor.value()) : 0;
    Record596ba0 *to = self->cursor190.select(node)
                           ? reinterpret_cast<Record596ba0 *>(self->cursor190.value())
                           : 0;
    if (from && to) {
        const u8 *state = self->selectState(node);
        *self->cursor190.selectState(node) = state ? *state : 0;
        *to = *from;
    }
    return 0;
}
