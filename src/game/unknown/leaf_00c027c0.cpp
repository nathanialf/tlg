/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>
#include "tlg_device_thunk.h"
#include "tlg_game_object00e030d0.h"

/* derived names: a record of 0x78 bytes: an int, clear when made, and an
 * Object00e030d0 at +0x8. Its fields are not traced. */
struct Record00c027c0 { /* derived name */

    Record00c027c0() : unknown0(0) {}

    int unknown0;
    Object00e030d0 held8; /* +0x8 */
};

/* derived names: a handler of the device owners' tables: asks the device at
 * +0xf0 for a slot of the record's size for its argument (method 0) and
 * makes a Record00c027c0 in it (placement new, the slot tested first, as
 * FUN_00c03000); then dispatches the nodes at +0x28 and +0x30 of its
 * argument through the owner's handler table, in that order (as
 * FUN_00c060d0); returns 0. Handler unknown. */
int FUN_00c027c0(DeviceOwner583950 *self, void *arg) /* derived name */
{
    void *slot = self->device->vtable->method0(self->device, arg, sizeof(Record00c027c0));
    if (slot)
        new (slot) Record00c027c0();
    self->dispatch(static_cast<Node583950 *>(arg)->child);
    self->dispatch(static_cast<Node583950 *>(arg)->child30);
    return 0;
}
