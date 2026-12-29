/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_object016b7e70.h"

/* derived names: the value a node keeps in the owner's list for the
 * handlers of FUN_00525530's table at +0xfa8: two Object016b7e70 (the
 * same pair FUN_0059e8d0 keeps on its stack at -0xe0 and -0x88), then
 * seven ints, 0xd0 bytes in all (FUN_0059d7d0 asks the device for 0xd0).
 * Its destructor empties both objects, then their destructors run, the
 * second first. */
struct Pair0059d8f0 { /* derived name */

    /* both objects made empty, then the ints (-1, -1, 0, -1) at +0xb0 (one
     * 16-byte store of the constant at 0x1531680), -1 and 0 at +0xc0 (one
     * 8-byte store) and 0 at +0xc8 (FUN_0059d7d0) */
    Pair0059d8f0()
        : unknownb0(-1), unknownb4(-1), unknownb8(0), unknownbc(-1), unknownc0(-1), unknownc4(0),
          unknownc8(0)
    {
    }

    ~Pair0059d8f0()
    {
        first.reset();
        second.reset();
    }

    Object016b7e70 first;  /* +0x0 */
    Object016b7e70 second; /* +0x58 */
    int unknownb0;         /* +0xb0 */
    int unknownb4;         /* +0xb4 */
    int unknownb8;         /* +0xb8 */
    int unknownbc;         /* +0xbc */
    int unknownc0;         /* +0xc0 */
    int unknownc4;         /* +0xc4 */
    int unknownc8;         /* +0xc8 */
};

/* derived names: a handler whose address FUN_00525530 stores in the same
 * table as FUN_0059d8f0's: asks the device at +0xf0 for 0xd0 bytes for its
 * node (method 0) and makes an empty pair there when it gets them; returns
 * 0. Handler unknown. */
int FUN_0059d7d0(DeviceOwner583950 *self, Node583950 *node) /* derived name */
{
    void *slot = self->device->vtable->method0(self->device, node, sizeof(Pair0059d8f0));
    if (slot)
        new (slot) Pair0059d8f0;
    return 0;
}

/* derived names: a handler whose address FUN_00525530 stores at +0x1038 of
 * the object it constructs (index 18 of the table at +0xfa8): a node found
 * in the owner's list has the pair its value holds destroyed in place.
 * Returns 0. Handler unknown. */
int FUN_0059d8f0(Owner583950 *self, Node583950 *node) /* derived name */
{
    if (self->cursor.select(node)) {
        Pair0059d8f0 *pair = reinterpret_cast<Pair0059d8f0 *>(self->cursor.value());
        if (pair)
            pair->~Pair0059d8f0();
    }
    return 0;
}

/* derived names: a handler of the same kind (FUN_00596f80's body over the
 * pair): the node is made the current one of the owner's two lists, its state
 * byte copied from the first to the second, and the first list's pair
 * assigned to the second's. Returns 0. Handler unknown. */
// NONMATCHING: 217/220, 816 of 823 bytes (r930): the base asks a second time whether the two are one object
// (0x59dcf3, 0x59dcf6) and tests the second object's flags from its own address (0x59dd05), this build folds
// the second question into the first. With the assignment out of line in the class's file, or beside
// FUN_00c136f0, it stays a call: 136 of 220 (r932, r934).
int FUN_0059da80(FrameOwner583950 *self, Node583950 *node) /* derived name */
{
    Pair0059d8f0 *from =
        self->cursor.select(node) ? reinterpret_cast<Pair0059d8f0 *>(self->cursor.value()) : 0;
    Pair0059d8f0 *to = self->cursor190.select(node)
                           ? reinterpret_cast<Pair0059d8f0 *>(self->cursor190.value())
                           : 0;
    if (from && to) {
        const u8 *state = self->selectState(node);
        *self->cursor190.selectState(node) = state ? *state : 0;
        *to = *from;
    }
    return 0;
}
