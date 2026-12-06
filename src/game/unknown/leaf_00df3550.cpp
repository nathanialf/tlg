/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

class JsDeviceContext;

/* derived names: a render resource as FUN_01312910 and Map (FUN_0131a010)
 * take it; its fields are not read here */
struct Resource00df3550;

/* derived names: the object the pointer at 0x5835fb0 holds
 * (leaf_00df2f80.cpp): the device context at +0x2d8, a resource the CPU
 * reads at +0x8800 and the two resources copied into it at +0x8808 and
 * +0x8810 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2d8];
    JsDeviceContext *unknown2d8; /* +0x2d8 */
    u8 unknown2e0[0x8520];
    Resource00df3550 *unknown8800; /* +0x8800 */
    Resource00df3550 *unknown8808; /* +0x8808 */
    Resource00df3550 *unknown8810; /* +0x8810 */
};

extern Object05835fb0 *D_5835fb0;

/* derived names: what Map fills: the mapped bytes and an int at +0x8 the
 * rows' count is multiplied by */
struct Mapped00df3550 { /* derived name */
    void *data;         /* +0x0 */
    u32 pitch;          /* +0x8 */
};

/* derived names: the caller's destination: its bytes at +0x0, a count at
 * +0xc */
struct Destination00df3550 { /* derived name */
    void *data;              /* +0x0 */
    u8 unknown8[4];
    u32 count; /* +0xc */
};

/* derived name: the second resource copied into the first (the two ints the
 * subresources, by their order; not traced) */
void FUN_01312910(JsDeviceContext *self, Resource00df3550 *destination, u32 destinationIndex,
                  Resource00df3550 *source, u32 sourceIndex); /* derived name */

/* JsDeviceContext's Map (its assertion's name, 0x15cd3db; slot 19), declared
 * as leaf_0131b190.cpp declares it: the arguments' types are not traced
 * there. A negative result is a failure. */
int FUN_0131a010(JsDeviceContext *self, void *a, void *b, void *c, void *d, void *e,
                 void *f); /* derived name */

struct Object00df3550; /* derived name */

/* derived names: a method of the vtable at 0x16bd3b0's class by its place
 * (beside FUN_00df2f80; no caller found): the resources at +0x8808 and
 * +0x8810 are each copied into the one at +0x8800, mapped for reading and
 * copied out to a destination, count times the mapped pitch bytes. Nothing
 * unmaps. Returns 1. */
int FUN_00df3550(Object00df3550 *, Destination00df3550 *first,
                 Destination00df3550 *second) /* derived name */
{
    JsDeviceContext *context = D_5835fb0->unknown2d8;
    Mapped00df3550 mapped;

    FUN_01312910(context, D_5835fb0->unknown8800, 0, D_5835fb0->unknown8808, 0);
    if (FUN_0131a010(context, D_5835fb0->unknown8800, 0, (void *)1, 0, 0, &mapped) >= 0) {
        memcpy(first->data, mapped.data, mapped.pitch * first->count);
    }
    FUN_01312910(context, D_5835fb0->unknown8800, 0, D_5835fb0->unknown8810, 0);
    if (FUN_0131a010(context, D_5835fb0->unknown8800, 0, (void *)1, 0, 0, &mapped) >= 0) {
        memcpy(second->data, mapped.data, mapped.pitch * second->count);
    }
    return 1;
}
