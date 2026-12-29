/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_device_thunk.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_ragdollparameters0135b640.h"
#include "tlg_game_record005a4840.h"

/* derived names: every element of the array made as a copy of the value at
 * the same index of `values` (func_005a4140.cpp) */
void FUN_0135c240(Array05943280<Element0135b560> &elements, const Element0135b560 *values);

/* the parameters' array over another's: the elements by the function above
 * (called at 0x5a0ba4, 0x5a0c35 and 0x5a0cd8) */
template <> inline void Array05943280<Element0135b560>::assignOwned(const Array05943280 &other)
{
    if (this == &other)
        return;
    unsigned size = other.count;
    clearOwned(size);
    if (size) {
        count = size;
        FUN_0135c240(*this, other.data);
    }
}

/* derived names: two words, copied one element at a time, both words at once (0x5a09a0) */
struct Pair5a00c0 { /* derived name */

    Pair5a00c0(const Pair5a00c0 &other)
    {
        *this = other;
    }

    int unknown0;
    int unknown4; /* +0x4 */
};

/* derived names: the record FUN_005a00c0 builds in its slot, 0x178 bytes:
 * twelve locked arrays, two records of references, an int and two references
 * cleared. FUN_005a0730 copies one over another: the elements of the first
 * three arrays are eight bytes aligned to four, those of the next three the
 * ragdoll parameters' (0x5a0ba4), those of the last six references. */
struct Record5a00c0 { /* derived name */

    Record5a00c0() : unknown160(0) {}

    Record5a00c0 &operator=(const Record5a00c0 &other)
    {
        unknown0.assignOwned(other.unknown0);
        unknown18.assignOwned(other.unknown18);
        unknown30.assignOwned(other.unknown30);
        unknown48.assignOwned(other.unknown48);
        unknown60.assignOwned(other.unknown60);
        unknown78.assignOwned(other.unknown78);
        unknown90 = other.unknown90;
        unknowna8 = other.unknowna8;
        unknownc0 = other.unknownc0;
        unknownd8 = other.unknownd8;
        unknownf0 = other.unknownf0;
        unknown108 = other.unknown108;
        unknown120 = other.unknown120;
        unknown140 = other.unknown140;
        unknown160 = other.unknown160;
        unknown168 = other.unknown168;
        unknown170 = other.unknown170;
        return *this;
    }

    Array01343a80<Pair5a00c0> unknown0;
    Array01343a80<Pair5a00c0> unknown18;                   /* +0x18 */
    Array01343a80<Pair5a00c0> unknown30;                   /* +0x30 */
    Array01343a80<Element0135b560> unknown48;              /* +0x48 */
    Array01343a80<Element0135b560> unknown60;              /* +0x60 */
    Array01343a80<Element0135b560> unknown78;              /* +0x78 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown90;  /* +0x90 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknowna8;  /* +0xa8 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknownc0;  /* +0xc0 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknownd8;  /* +0xd8 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknownf0;  /* +0xf0 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown108; /* +0x108 */
    Record005a4840 unknown120;                             /* +0x120 */
    Record005a4840 unknown140;                             /* +0x140 */
    int unknown160;                                        /* +0x160 */
    AtomicRef0045c470<Object016b9108> unknown168;          /* +0x168 */
    AtomicRef0045c470<Object016b9108> unknown170;          /* +0x170 */
};

/* derived names: a handler whose address FUN_00525530 takes: asks the device
 * at +0xf0 for a slot for its argument (method 0, the record's size) and
 * builds a Record5a00c0 in it (placement new, the slot tested first);
 * returns 0. Handler unknown. */
int FUN_005a00c0(DeviceOwner583950 *self, void *arg) /* derived name */
{
    void *slot = self->device->vtable->method0(self->device, arg, sizeof(Record5a00c0));
    if (slot)
        new (slot) Record5a00c0();
    return 0;
}

/* derived names: a handler of the same kind (FUN_00596f80's body over this
 * record): the node is made the current one of the owner's two lists, its
 * state byte copied from the first to the second, and the first list's record
 * copied over the second's. Returns 0. Handler unknown. */
int FUN_005a0730(FrameOwner583950 *self, Node583950 *node) /* derived name */
{
    Record5a00c0 *from =
        self->cursor.select(node) ? reinterpret_cast<Record5a00c0 *>(self->cursor.value()) : 0;
    Record5a00c0 *to = self->cursor190.select(node)
                           ? reinterpret_cast<Record5a00c0 *>(self->cursor190.value())
                           : 0;
    if (from && to) {
        const u8 *state = self->selectState(node);
        *self->cursor190.selectState(node) = state ? *state : 0;
        *to = *from;
    }
    return 0;
}
