/* src/include/tlg_game_object016cefb0.h: the class whose vtable is at
 * 0x16cefb0 (config/vtables.derived.base.txt; stored by FUN_00b383d0, the
 * slot 9 of the class at 0x16b57c0 that makes it, 0xa0 bytes: `mov edi,
 * 0xa0`). Derived from Object016cc6c0 (tlg_game_object016cc6c0.h): the
 * creator stores its vptrs (0x16cccc0 and 0x16cc450's, then 0x16cc6c0's)
 * before this class's, each kept by the reference counts taken between
 * them (0xb3853d to 0xb385b3). Its vtable group: the primary vtable's 11
 * slots (the family's 0x137bf60, 0x137bf70, 0x69a0, then 0x13937c0,
 * 0x1393820, 0x13939a0, 0x58a0, 0x1393b00 and the overriders 0x137c110,
 * 0x137c160, 0x137c170 of the base at +0x10's three slots), the base at
 * +0x10's (offset to top -0x10: the thunks 0x137bf90, 0x137bfe0,
 * 0x137bff0), -0x28 (the thunk 0x1393780 of the primary slot 5,
 * FUN_013939a0), -0x30 (0x1393790 of slot 4, FUN_01393820, and 0x13937b0
 * of slot 7, FUN_01393b00) and -0x38 (0x58a0, the primary slot 6). All
 * names derived. */
#ifndef TLG_GAME_OBJECT016CEFB0_H
#define TLG_GAME_OBJECT016CEFB0_H

#include "tlg_game_multibase.h"
#include "tlg_game_object016cc6c0.h"
#include "tlg_game_object016cf9f8.h"

/* derived names: the objects FUN_01393820 reads at +0x40 and +0x48
 * (leaf_01393820.cpp) */
struct Object01393820_40;
class Object01393820_48;

/* derived names: what slot 9 of the class at 0x16b57c0 is given (FUN_00b383d0):
 * the request of Object016cc6c0 (the held object at +0x0, its target at
 * +0x8, kept by the slot as the class's linked object when it is a
 * ParticleGenerateObjectInformation), then the three pointers the new
 * object keeps at +0x40, +0x48 and +0x50 (the first two copied as one
 * 16-byte move, 0xb38590) */
struct Request016cefb0 : Request016cc6c0 { /* derived name */
    Object01393820_40 *unknown10;          /* +0x10 */
    Object01393820_48 *unknown18;          /* +0x18 */
    void *unknown20;                       /* +0x20: not traced */
};

class Base016cefb0_28 /* derived name */
{
  public:
    virtual void FUN_013939a0() = 0; /* derived name */
};

class Base016cefb0_30 /* derived name */
{
  public:
    virtual int FUN_01393820() = 0;  /* derived name; its thunk 0x1393790 */
    virtual void FUN_01393b00() = 0; /* derived name; its thunk 0x13937b0, parameters not traced */
};

/* The base holds the two pointers behind its vptr: FUN_00b383d0 stores them
 * as one pair (0xb385ab) before the vptrs of the class made (0xb385b0 on),
 * the pointer at +0x50 after them (0xb385eb). */
class Base016cefb0_38 /* derived name */
{
  public:
    Base016cefb0_38(Object01393820_40 *first, Object01393820_48 *second)
        : unknown40(first), unknown48(second)
    {
    }

    virtual int slot0() = 0; /* derived name; 0x58a0, not traced */

  protected:
    Object01393820_40 *unknown40; /* +0x8, +0x40 of Object016cefb0 */
    Object01393820_48 *unknown48; /* +0x10, +0x48 of Object016cefb0 */
};

class Object05832ea8; /* leaf_01393820.cpp */

/* The six values at +0x64: cleared as one block of 24 bytes ahead of the zeros
 * at +0x80 (FUN_00b383d0, 0xb385f3 and 0xb385f8 against 0xb38600); the last
 * three are copied together from the source (FUN_01393820, 0x13938f2 to
 * 0x139390d). Field names derived. */
struct Motion016cefb0 /* derived name */
{
    Motion016cefb0()
        : unknown0(0), unknown4(0.0f), unknown8(0), unknownc(0), unknown10(0.0f), unknown14(0)
    {
    }

    int unknown0;    /* +0x0 */
    float unknown4;  /* +0x4 */
    int unknown8;    /* +0x8 */
    int unknownc;    /* +0xc */
    float unknown10; /* +0x10 */
    int unknown14;   /* +0x14 */
};

class Object016cefb0 /* derived name */
    : public Object016cc6c0,
      public Base016cefb0_28,
      public Base016cefb0_30,
      public Base016cefb0_38
{
  public:
    /* inlined in FUN_00b383d0 (0xb3852a to 0xb38622): the bases, the
     * request's three pointers and the owner, the fields from +0x64 cleared,
     * then the owner's collisionY tested and its linked object's wholeScale
     * copied (the two read after the clears are stored) */
    Object016cefb0(Object016b57c0 *owner, const Request016cefb0 &request)
        : Object016cc6c0(owner, request), Base016cefb0_38(request.unknown10, request.unknown18),
          unknown50(request.unknown20), unknown58(owner), unknown80(0.0f), unknown84(0.0f)
    {
        unknown60 = owner->collisionY != 0;
        wholeScale = static_cast<Object016b5860 *>(owner->linked)->wholeScale;
    }

    /* Slot 3 of the primary vtable (0x13937c0, leaf_013937c0.cpp). */
    virtual void slot3(); /* derived name */
    /* Slot 4: the overrider of the base at +0x30's first slot (its thunk
     * 0x1393790 calls it and returns 1, the constant folded) */
    int FUN_01393820();
    /* Slot 5 of the primary vtable (its pointer at 0x16cefe8). */
    void FUN_013939a0();
    /* Slot 6: 0x58a0, the base at +0x38's one slot */
    int slot0(); /* derived name */
    /* Slot 7: 0x1393b00 (not written) */
    void FUN_01393b00();
    /* Slots 8 to 10: the family's overriders of the base at +0x10's slots
     * (0x137c110, 0x137c160, 0x137c170) */
    int FUN_0137ba60();
    void FUN_0137ba50();
    void FUN_0137ba70(int bits);

  private:
    /* the motion's last three (+0x70 on) from the target when it is of the type at
     * 0x5832ea8 (leaf_01393820.cpp) */
    void keepSource(const Object05832ea8 *source); /* derived name */

    /* the request's description, held at +0x20 as the counted base
     * (Object016cf9f8's records, tlg_game_object016cf9f8.h) */
    Records016cf9f8 *records() const /* derived name */
    {
        return static_cast<Records016cf9f8 *>(unknown20.get());
    }

    void *unknown50; /* +0x50: not traced */
    /* +0x58: the information object that made this one (FUN_00b383d0's
     * this); FUN_013939a0 does nothing without it */
    Object016b57c0 *unknown58;
    int unknown60;         /* +0x60: its collisionY set; FUN_01393820 ors it into +0x48's flags */
    Motion016cefb0 motion; /* +0x64 */
    float wholeScale;      /* +0x7c: the linked object's (ParticleGenerateObjectInformation) */
    float unknown80; /* +0x80: a sum (FUN_01393b00: `vaddss xmm0, xmm0, [r14 + 0x80]`, 0x1395655) */
    float unknown84; /* +0x84: cleared by FUN_01393820; a float to FUN_01393b00 (0x13954c3) */
    u8 unknown88[8];
    /* +0x90: the direction of the last element of the lists FUN_013939a0
     * walks, normalised */
    Direction0137c090 direction;
};

#endif
