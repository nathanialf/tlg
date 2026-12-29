/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_device_thunk.h"
#include "tlg_game_record00596ba0.h"

/* derived names: a handler whose address FUN_00525530 takes (lea at
 * 0x52599e): asks the device at +0xf0 for a slot for its argument (method
 * 0, the record's size rounded up to 16 bytes) and builds a Record596ba0 in
 * it (placement new, the slot tested first); returns 0. Handler unknown. */
int FUN_00596ba0(DeviceOwner583950 *self, void *arg) /* derived name */
{
    void *slot =
        self->device->vtable->method0(self->device, arg, (sizeof(Record596ba0) + 15) & ~15);
    if (slot)
        new (slot) Record596ba0();
    return 0;
}

/* derived names: a handler whose address FUN_00525530 takes (lea at
 * 0x525b86), FUN_00596ba0's undoing: the node is made the current one of the
 * owner's list and the record in its storage torn down; returns 0. Handler
 * unknown. */
int FUN_00596d20(Owner583950 *self, void *arg) /* derived name */
{
    unsigned found;
    if (!self->find(arg, found))
        return 0;
    self->cursor.current = found;
    Record596ba0 *record = reinterpret_cast<Record596ba0 *>(self->currentValue());
    if (record)
        record->~Record596ba0();
    return 0;
}
