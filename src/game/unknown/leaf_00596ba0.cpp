/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_device_thunk.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_object0134f620.h"

/* derived names: the record FUN_00596ba0 builds in its slot: a locked
 * array, an eight-byte field cleared and five locked arrays (each lock made
 * free after its array's owner index: `mov dword [rbx+0x14], 0`), 0x98
 * bytes. FUN_00596d20 tears it down: the block at +0x18 released and each
 * array of references the first array holds deleted (`call 0x134f620`, then
 * operator delete), then the arrays last first, the one at +0x38 through
 * the references' array destructor (`lea rdi, [r14+0x38]; call
 * 0x134f620`); the other element types are not traced (only their blocks
 * are released). */
struct Record596ba0 { /* derived name */

    Record596ba0() : unknown18(0) {}

    ~Record596ba0()
    {
        releaseBlock(unknown18);
        const unsigned count = unknown0.size();
        for (unsigned i = 0; i < count; ++i)
            delete unknown0.at(i);
    }

    Array01343a80<Object0134f620 *> unknown0;
    void *unknown18;                                      /* +0x18 */
    Array01343a80<void *> unknown20;                      /* +0x20 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown38; /* +0x38 */
    Array01343a80<void *> unknown50;                      /* +0x50 */
    Array01343a80<void *> unknown68;                      /* +0x68 */
    Array01343a80<void *> unknown80;                      /* +0x80 */
};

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
