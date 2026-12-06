/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_name.h"

/* derived names: the value a node of kind 1 keeps in the owner's list, as
 * far as FUN_00c05e90 reads it: a Name at +0x8 */
struct NameValue00c05e90 { /* derived name */
    u8 unknown0[8];
    Name name; /* +0x8 */
};

/* derived names: the handler of kind 1 of the 'XFIT' owners' default table
 * (FUN_00525530 stores it at +0x42a0 of its object): finds the node its
 * argument refers to in the owner's list (from the current index to the
 * end, then from the start), makes it the current one and gives that
 * node's value the owner's value as a Name (its int value is the Name's
 * index: the index read once for the test and the raise, again for the
 * store after the old one is released). Returns 0. */
int FUN_00c05e90(ValueOwner583950 *self, void *arg) /* derived name */
{
    NamedNode583950 *node = static_cast<NamedNode583950 *>(arg);
    unsigned found;
    if (!self->find(node->target, found))
        return 0;
    self->cursor.current = found;
    NameValue00c05e90 *value = reinterpret_cast<NameValue00c05e90 *>(self->currentValue());
    if (value)
        value->name = *reinterpret_cast<const Name *>(&self->intValue);
    return 0;
}
