/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"

/* derived names: a handler whose address FUN_00525530 takes (lea at
 * 0x525a08): asks the device at +0xf0 for a 12-byte slot for its argument
 * (method 0 with 12) and clears it when it gets one (three ints: the base
 * stores 8 bytes at +0 and 4 at +8 (0x57fc33, 0x57fc3a), the order 3.7.1
 * gives when the first is an integer (D113); the 12-byte slot cleared at
 * 0xc030ae is stored 4 then 8. No reader of the slot is traced),
 * then dispatches the node at +0x28 of its argument through the owner's
 * handler table; returns 0. Handler unknown. */
int FUN_0057fc10(DeviceOwner583950 *self, void *arg) /* derived name */
{
    int *value = static_cast<int *>(self->device->vtable->method0(self->device, arg, 12));
    if (value) {
        value[0] = 0;
        value[1] = 0;
        value[2] = 0;
    }
    self->dispatch(static_cast<Node583950 *>(arg)->child);
    return 0;
}
