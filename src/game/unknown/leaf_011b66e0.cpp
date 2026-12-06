/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_simd.h"

/* derived names: the request FUN_00912740 works on, told apart by its kind
 * (`mov eax, [rdx + 8]; dec eax; cmp eax, 0xc` at 0x912788), and the
 * request of kind 8: five words, two points and a pointer, none of them
 * traced further. The kind is stored before the vtable's address
 * (0x11b6729, 0x11b6730), so a base's constructor sets it and the request's
 * own stores its vtable after: the one at 0x16d6528
 * (config/vtables.derived.base.txt), whose two slots are the shared empty
 * destructor and the shared deleting one, so the destructors are inline and
 * empty and this file emits the vtable. */
class Request00912740 /* derived name */
{
  public:
    explicit Request00912740(int kind) : kind(kind) {}

    virtual ~Request00912740() {}

    int kind; /* +0x8 */
};

struct Block016d6528 /* derived name */
{
    Vec4 unknown0;  /* +0x0 */
    Vec4 unknown10; /* +0x10 */
};

static const int kKind8 = 8; /* derived name */

class Object016d6528 : public Request00912740 /* derived name */
{
  public:
    Object016d6528(u32 unknownc, u32 unknown10, u32 unknown14, u32 unknown18, u32 unknown1c,
                   const Block016d6528 &block, void *owner)
        : Request00912740(kKind8), unknownc(unknownc), unknown10(unknown10), unknown14(unknown14),
          unknown18(unknown18), unknown1c(unknown1c), block(block), owner(owner)
    {
    }

    virtual ~Object016d6528() {}

    u32 unknownc;        /* +0xc */
    u32 unknown10;       /* +0x10 */
    u32 unknown14;       /* +0x14 */
    u32 unknown18;       /* +0x18 */
    u32 unknown1c;       /* +0x1c */
    Block016d6528 block; /* +0x20 */
    void *owner;         /* +0x40 */
};

/* derived names: the object FUN_011b66e0 is called on, as far as it reads
 * it */
struct Object011b66e0 /* derived name */
{
    void *owner; /* +0x0 */
    u8 unknown8[0x2c];
    u32 unknown34; /* +0x34 */
    u32 unknown38; /* +0x38 */
    u32 unknown3c; /* +0x3c */
    u8 unknown40[0x10];
    u32 unknown50; /* +0x50 */
    u32 unknown54; /* +0x54 */
    u8 unknown58[0x38];
    Block016d6528 block; /* +0x90 */
};

struct Target00912740; /* derived name */

/* FUN_014665e0 reads three floats and an int of its second argument, three
 * floats of its third and fourth, and five floats handed over in registers
 * (the first four put together into one vector at 0x1466605) */
void FUN_014665e0(Object011b66e0 *self, const void *unknown1, const float *unknown2,
                  const float *unknown3, float x, float y, float z, float w,
                  float unknown8);                                   /* derived name */
void FUN_00912740(Target00912740 *target, Request00912740 *request); /* derived name */

/* derived names: FUN_014665e0 on the object with the arguments after the
 * target, then a request of kind 8 filled from the object and handed to
 * the target. */
// NONMATCHING: the five words' registers: 153 bytes against 155, every instruction in the
// base's order, but the build holds the word of +0x3c in r9d and the next four in ecx, edx,
// esi, edi where the base holds the first four in ecx, edx, esi, edi and the word of +0x54 in
// r9d (the same IR order of loads and stores as the schedule; the allocation order differs).
void FUN_011b66e0(Object011b66e0 *self, Target00912740 *target, const void *unknown1,
                  const float *unknown2, const float *unknown3, float x, float y, float z, float w,
                  float unknown8) /* derived name */
{
    FUN_014665e0(self, unknown1, unknown2, unknown3, x, y, z, w, unknown8);
    Object016d6528 request(self->unknown3c, self->unknown34, self->unknown38, self->unknown50,
                           self->unknown54, self->block, self->owner);
    FUN_00912740(target, &request);
}
